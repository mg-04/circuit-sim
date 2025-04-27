#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <memory>
#include "circuit.h"
#include <algorithm>


// reference: https://web.stanford.edu/class/ee133/handouts/general/spice_ref.pdf

float G[MAT_SIZE][MAT_SIZE];
float Ivec[MAT_SIZE];
float v[MAT_SIZE], v_prev[MAT_SIZE];
float t = 0.0f;

// — Example input functions —
// float step5(float t) { return t >= 1e-4f ? 5.0f : 0.0f; }
// float dc5(float t) { return 5.0f; }
// float dc10(float t) { return 10.0f; }
// float dc0(float t) { return 0.0f; }
// float sin5(float t) { return 5.0f * sinf(2.0f * M_PI * 1000.0f * t); }
// two‑tone source: 100 Hz + 10 kHz, 1 V each
float two_tone(float t) {
    return sinf(2.0f * M_PI * 100.0f * t)
         + sinf(2.0f * M_PI * 10000.0f * t);
}

std::vector<Component> components;

float convertSPICENumToFloat(std::string input) {
    // dictionary corresponds between suffix and exponent
    std::unordered_map<char, int> suffixToExponent = {
        {'t', 12},
        {'g', 9},
        {'x', 6},
        {'k', 3},
        {'m', -3},
        {'u', -6},
        {'n', -9},
        {'p', -12},
        {'f', -15}
    };

    int exponent = 0;
    int num = 1;
    int splitPoint = -1;
    char curr;

    // find the start of the suffix
    for (int i = 0; i < input.size(); i++) {
        curr = std::tolower(input[i], std::locale());
        if (suffixToExponent.count(curr) > 0) {
            exponent = suffixToExponent[curr];
            splitPoint = i;
            break;
        } else if (curr == 'e') {
            // find the exponent
            if (i + 1 < input.size()) {
                exponent = std::stoi(input.substr(i + 1));
            }
            splitPoint = i;
            break;
        }
    }

    // read the number up to the suffix
    if (splitPoint != -1) {
        num =  std::stof(input.substr(0, splitPoint));
        return num * pow(10, exponent);
    } else {
        return std::stof(input);
    }
} 

void parseLine(const std::string& line) {
    std::istringstream iss(line);
    std::string token;
    std::vector<std::string> tokens;
    while (iss >> token) {
        tokens.push_back(token);
    }

    if (tokens[0] == ".END") {
        return;
    }

    std::unique_ptr<Component> componentPtr = nullptr;

    if (tokens[0][0] == 'V' || tokens[0][0] == 'I') {
        // voltage source: Vname N+ N- DCValue
        // first case is DC
        TransientSource result;
        std::stringstream ss(line);
        std::string token;

        std::string source_name;
        if (!(ss >> source_name) || source_name.empty()) {
            throw std::runtime_error("Source name is empty or invalid.");
        }

        // 2. Read Nodes (consume them, assume at least 2 nodes)
        std::string node1, node2;
        if (!(ss >> node1 >> node2)) {
            throw std::runtime_error("Could not read source nodes for " + source_name);
        }

        // 3. Identify Function Type or DC value
        if (!(ss >> token)) {
            throw std::runtime_error("Could not read transient function or DC value for " + source_name);
        }

        std::string upper_token = token;
        std::transform(upper_token.begin(), upper_token.end(), upper_token.begin(), ::toupper);

        std::string source_type;

        // Check for explicit DC keyword
        if (upper_token == "DC") {
            source_type = "DC";
            if (!(ss >> token)) {
                throw std::runtime_error("Expected DC value after 'DC' keyword for " + source_name);
            }
            // The next token *is* the DC value
            try {
                auto dc_source_ptr = std::make_unique<TransientSource>();
                dc_source_ptr->type = SPICE_FUNC_DC;
                dc_source_ptr->params.dc_value = convertSPICENumToFloat(token);

                VSrc* vsrc = new VSrc();
                vsrc->n1 = std::stoi(node1);
                vsrc->n2 = std::stoi(node2);
                vsrc->ni = 0; // Will need to be reassigned later when we know how many nodes we have
                vsrc->src = dc_source_ptr.release();
            } catch (const std::exception& e) {
                throw std::runtime_error("Expected DC value after 'DC' keyword for " + source_name + ": " + e.what());
            }
        }
        // Check for transient function keywords
        else if (upper_token == "PULSE") result.type = SPICE_FUNC_PULSE;
        else if (upper_token == "SIN") result.type = SPICE_FUNC_SIN;
        else {
            // Not a keyword, assume it's an implicit DC value
            result.type = SPICE_FUNC_DC;
            try {
                auto dc_source = std::make_unique<TransientSource>();
                dc_source->type = SPICE_FUNC_DC;
                dc_source->params.dc_value = static_cast<double>(convertSPICENumToFloat(token));
                add_vsrc(std::stoi(node1), std::stoi(node2), 0, dc_source.release());
            } catch (const std::exception& e) {
                throw std::runtime_error("Expected function keyword or DC value, got '" + token + "' for " + source_name + ": " + e.what());    
            } catch (const std::exception& e) {
                throw std::runtime_error("Expected function keyword or DC value, got '" + token + "' for " + source_name + ". Parse error: " + e.what());
            }
        }

        // 4. Extract and Parse Parameters if it's not DC
        if (result.type != SPICE_FUNC_DC) {
            // Get the rest of the line containing parameters
            std::string params_str;
            std::getline(ss, params_str);

            // Trim leading/trailing whitespace and optional parentheses
            size_t first = params_str.find_first_not_of(" \t(");
            size_t last = params_str.find_last_not_of(" \t)");
            if (first == std::string::npos || last == std::string::npos) {
                params_str = ""; // Empty parameter list
            } else {
                params_str = params_str.substr(first, (last - first + 1));
            }


            std::stringstream param_ss(params_str);
            std::string param_token;
            std::vector<double> values;

            try {
                // Read all parameter tokens into a temporary vector
                while (param_ss >> param_token) {
                    values.push_back(parse_value_with_unit(param_token));
                }

                // Assign parameters based on type and expected count
                switch (result.type) {
                    case SourceType::PULSE:
                        if (values.size() == 7) {
                            result.parameters = PulseParams{values[0], values[1], values[2], values[3], values[4], values[5], values[6]};
                        } else { throw std::runtime_error("Expected 7 parameters for PULSE, got " + std::to_string(values.size())); }
                        break;
                    case SourceType::SIN:
                        if (values.size() == 6) {
                            result.parameters = SinParams{values[0], values[1], values[2], values[3], values[4], values[5]};
                        } else if (values.size() == 5) { // Handle optional PHI (defaults to 0)
                            result.parameters = SinParams{values[0], values[1], values[2], values[3], values[4], 0.0};
                        } else if (values.size() == 4) { // Handle optional THETA, PHI (default 0)
                            result.parameters = SinParams{values[0], values[1], values[2], values[3], 0.0, 0.0};
                        } // Add more defaults if needed per specific SPICE variant spec
                        else { throw std::runtime_error("Expected 4, 5, or 6 parameters for SIN, got " + std::to_string(values.size())); }
                        break;
                    case SourceType::EXP:
                        if (values.size() == 6) {
                            result.parameters = ExpParams{values[0], values[1], values[2], values[3], values[4], values[5]};
                        } else { throw std::runtime_error("Expected 6 parameters for EXP, got " + std::to_string(values.size())); }
                        break;
                    case SourceType::PWL:
                        if (values.size() >= 2 && values.size() % 2 == 0) {
                            PwlParams pwl_params;
                            for (size_t i = 0; i < values.size(); i += 2) {
                                pwl_params.points.push_back({values[i], values[i+1]});
                                // Basic check for time monotonicity (optional)
                                // if (i >= 2 && pwl_params.points.back().time < pwl_params.points[pwl_params.points.size()-2].time) {
                                //    std::cerr << "Warning: PWL time points not monotonically increasing for " << result.name << std::endl;
                                //}
                            }
                            result.parameters = pwl_params;
                        } else { throw std::runtime_error("Expected an even number of parameters (>= 2) for PWL, got " + std::to_string(values.size())); }
                        break;
                    // Add cases for SFFM, AM etc.
                    default:
                        throw std::logic_error("Internal error: Parameter parsing attempted for non-parameterized type."); // Should not happen
                }
            } catch (const std::exception& e) {
                result.type = SourceType::UNKNOWN; // Reset on error
                result.error_message = "Error parsing parameters for " + result.name + " (" + upper_token + "): " + e.what();
                return result;
            }
        }
        
        add_vsrc()
    } else if (tokens[0][0] == 'I') {
        // current source: Iname N+ N- <DC=DCValue>
        if (tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }

        add_isrc()
    } else if (tokens[0][0] == 'R') {
        // resistor: Rname N+ N- Value
        if (tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }

        add_res(std::stoi(tokens[1]), std::stoi(tokens[2]), convertSPICENumToFloat(tokens[3]));
    } else if (tokens[0][0] == 'C') {
        // capacitor: Cname N+ N- Value <IC=Initial Condition>

        if (tokens.size() != 5 && tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }
        float v0 = 0.0f;

        if (tokens.size() == 5) {
            v0 = convertSPICENumToFloat(tokens[4]);
        }

        add_cap(std::stoi(tokens[1]), std::stoi(tokens[2]), convertSPICENumToFloat(tokens[3]), 5e-6f, v0);
    } else if (tokens[0][0] == 'L') {
        // inductor: Lname N+ N- Value <IC=Initial Condition>
        if (tokens.size() != 5 && tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }

        float i0 = 0.0f;

        if (tokens.size() == 5) {
            i0 = convertSPICENumToFloat(tokens[4]);
        }

        add_ind(std::stoi(tokens[1]), std::stoi(tokens[2]), convertSPICENumToFloat(tokens[3]), 5e-6f, i0);
    } else {
        // something went wrong!
        std::cout << "Not implemented yet or error: " << line << std::endl;
        return;
    }

    //TODO: diode

    //TODO: analysis information

    if (nodes.count(std::stoi(tokens[1])) == 0) {
        Node *pNode = new Node{std::stoi(tokens[1]), {}};
        nodes[pNode->getId()] = pNode;
        pNode->addComponent(*componentPtr);
        componentPtr->setPositiveNode(pNode);
    } else {
        Node *pNode = nodes[std::stoi(tokens[1])];
        pNode->addComponent(*componentPtr);
        componentPtr->setPositiveNode(pNode);
    }

    if (nodes.count(std::stoi(tokens[2])) == 0) {
        Node *nNode = new Node{std::stoi(tokens[2]), {}};
        nodes[nNode->getId()] = nNode;
        nNode->addComponent(*componentPtr);
        componentPtr->setNegativeNode(nNode);
    } else {
        Node *nNode = nodes[std::stoi(tokens[2])];
        nNode->addComponent(*componentPtr);
        componentPtr->setNegativeNode(nNode);
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << std::endl;
        return 1;
    }

    std::string input_file = argv[1];
    std::ifstream file(input_file);
    if (!file.is_open()) {
        std::cerr << "File cannot be opened: " << input_file << std::endl;
        return 1;
    }

    std::string output_file = argv[2];
    std::ofstream output(output_file);
    if (!output.is_open()) {
        std::cerr << "File cannot be opened: " << output_file << std::endl;
        return 1;
    }

    // write header line of csv output file

    output << "time,vin,vout\n";

    std::string line;


    // skip first line of input file
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        } else if (line[0] == '*') {
            continue;
        } 

        // otherwise we have a valid line so we split the line by whitespace
        parseLine(line);
    }

    // print the nodes and their components
    for (const auto& node : nodes) {
        std::cout << "Node " << node.first << ": ";
        for (Component component : node.second->getComponents()) {
            std::cout << component.getName() << " ";
        }
        std::cout << std::endl;
    }

    file.close();
    return 0;

}