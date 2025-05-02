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

std::vector<std::tuple<int, int, TransientSource*>> vsrc_list;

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
        SpiceFuncType source_type;
        std::string new_line = (std::string)line;
        std::replace(new_line.begin(), new_line.end(), '(', ' '); 
        std::replace(new_line.begin(), new_line.end(), ')', ' '); 

        std::stringstream ss(new_line);
        std::string token;
        bool is_vsrc = tokens[0][0] == 'V';

        std::string source_name;
        if (!(ss >> source_name) || source_name.empty()) {
            throw std::runtime_error("Source name is empty or invalid.");
        }

        std::string node1, node2;
        if (!(ss >> node1 >> node2)) {
            throw std::runtime_error("Could not read source nodes for " + source_name);
        }

        if (!(ss >> token)) {
            throw std::runtime_error("Could not read transient function or DC value for " + source_name);
        }

        std::string upper_token = token;
        std::transform(upper_token.begin(), upper_token.end(), upper_token.begin(), ::toupper);

        // Check for explicit DC keyword
        if (upper_token == "DC") {
            source_type = SPICE_FUNC_DC;
            if (!(ss >> token)) {
                throw std::runtime_error("Expected DC value after 'DC' keyword for " + source_name);
            }
            // The next token *is* the DC value
            try {
                auto dc_source_ptr = std::make_unique<TransientSource>();
                dc_source_ptr->type = SPICE_FUNC_DC;
                dc_source_ptr->params.dc_value = convertSPICENumToFloat(token);
                int n1 = std::stoi(node1) - 1;
                int n2 = std::stoi(node2) - 1;

                if (!is_vsrc) {
                    add_isrc(n1, n2, dc_source_ptr.release());
                } else {
                    vsrc_list.push_back({n1, n2, dc_source_ptr.release()});
                }
                nnodes = std::max({nnodes, n1, n2});
            } catch (const std::exception& e) {
                throw std::runtime_error("Expected DC value after 'DC' keyword for " + source_name + ": " + e.what());
            }
        }
        // Check for transient function keywords
        else if (upper_token == "PULSE") source_type = SPICE_FUNC_PULSE;
        else if (upper_token == "SIN") source_type = SPICE_FUNC_SIN;
        else {
            // Not a keyword, assume it's an implicit DC value
            source_type = SPICE_FUNC_DC;
            try {
                float value = convertSPICENumToFloat(token);
                int n1 = std::stoi(node1) - 1;
                int n2 = std::stoi(node2) - 1;
                auto dc_source = std::make_unique<TransientSource>();
                dc_source->type = SPICE_FUNC_DC;
                dc_source->params.dc_value = value;
                if (!is_vsrc) {
                    add_isrc(n1, n2, dc_source.release());
                } else {
                    vsrc_list.push_back({n1, n2, dc_source.release()});
                }
                nnodes = std::max({nnodes, n1, n2});
            } catch (const std::exception& e) {
                throw std::runtime_error("Expected function keyword or DC value, got '" + token + "' for " + source_name + ": " + e.what());    
            }
        }

        if (source_type != SPICE_FUNC_DC) {
            // Get the rest of the line containing parameters
            std::string params_str;
            std::getline(ss, params_str);

            size_t first = params_str.find_first_not_of(" \t(");
            size_t last = params_str.find_last_not_of(" \t)");
            if (first == std::string::npos || last == std::string::npos) {
                params_str = "";
            } else {
                params_str = params_str.substr(first, (last - first + 1));
            }


            std::stringstream param_ss(params_str);
            std::string param_token;
            std::vector<float> values;

            try {
                // Read all parameter tokens into a temporary vector
                while (param_ss >> param_token) {
                    values.push_back(convertSPICENumToFloat(param_token));
                }
                auto source_ptr = std::make_unique<TransientSource>();
                // Assign parameters based on type and expected count
                switch (source_type) {
                    case SPICE_FUNC_DC:
                        // handled above
                        break;
                    case SPICE_FUNC_PULSE:
                        if (values.size() == 7) {
                            source_ptr->params.pulse = SpicePulseParams{values[0], values[1], values[2], values[3], values[4], values[5], values[6]};
                            source_ptr->type = SPICE_FUNC_PULSE;
                            int n1 = std::stoi(node1) - 1;
                            int n2 = std::stoi(node2) - 1;
                            if (!is_vsrc) {
                                add_isrc(n1, n2, source_ptr.release());
                            } else {
                                vsrc_list.push_back({n1, n2, source_ptr.release()});
                            }
                            nnodes = std::max({nnodes, n1, n2});
                        } else { throw std::runtime_error("Expected 7 parameters for Pulse, got " + std::to_string(values.size())); }
                        break;
                    case SPICE_FUNC_SIN:
                        if (values.size() == 6) {
                            source_ptr->params.sin = SpiceSinParams{values[0], values[1], values[2], values[3], values[4], values[5]};
                        } else if (values.size() == 5) { // Handle optional td
                            source_ptr->params.sin = SpiceSinParams{values[0], values[1], values[2], values[3], values[4], 0.0};
                        } else if (values.size() == 4) { // Handle optional td, a
                            source_ptr->params.sin = SpiceSinParams{values[0], values[1], values[2], values[3], 0.0, 0.0};
                        } else if (values.size() == 3) {// Handle optional td, a, phase
                            source_ptr->params.sin = SpiceSinParams{values[0], values[1], values[2], 0.0, 0.0, 0.0};
                        } 
                        else { throw std::runtime_error("Expected 4, 5, or 6 parameters for Sin, got " + std::to_string(values.size())); }
                        source_ptr->type = SPICE_FUNC_SIN;
                        int n1 = std::stoi(node1) - 1;
                        int n2 = std::stoi(node2) - 1;
                        if (!is_vsrc) {
                            add_isrc(n1, n2, source_ptr.release());
                        } else {
                            vsrc_list.push_back({n1, n2, source_ptr.release()});
                        }
                        nnodes = std::max({nnodes, n1, n2});
                        break;
                }
            } catch (const std::exception& e) {
                throw std::runtime_error("Error parsing parameters for " + source_name + " (" + upper_token + "): " + e.what());
            }
        }
        
    } else if (tokens[0][0] == 'R') {
        // resistor: Rname N+ N- Value
        if (tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }
        int n1 = std::stoi(tokens[1]) - 1;
        int n2 = std::stoi(tokens[2]) - 1;
        add_res(n1, n2, convertSPICENumToFloat(tokens[3]));
        nnodes = std::max({nnodes, n1, n2});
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

        int n1 = std::stoi(tokens[1]) - 1;
        int n2 = std::stoi(tokens[2]) - 1;
        nnodes = std::max({nnodes, n1, n2});
        add_cap(n1, n2, convertSPICENumToFloat(tokens[3]), 5e-6f, v0);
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

        int n1 = std::stoi(tokens[1]) - 1;
        int n2 = std::stoi(tokens[2]) - 1;
        nnodes = std::max({nnodes, n1, n2});

        add_ind(n1, n2, convertSPICENumToFloat(tokens[3]), 5e-6f, i0);
    } else {
        // something went wrong!
        std::cout << "Not implemented yet or error: " << line << std::endl;
        return;
    }

    //TODO: diode

    //TODO: analysis information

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

    output << "time,v1,v2,v3,v4\n";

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

    nnodes++;
    // add voltage sources to the circuit
    for (const auto& [n1, n2, src] : vsrc_list) {
        int ni = nnodes++;
        std::cout << "Adding voltage source: " << n1 << " " << n2 << " " << ni << std::endl;
        add_vsrc(n1, n2, ni, src);
    }

    //TODO: replace with actual data from SPICE
    float time_step = 5e-6f;
    int nsteps = 500;

    for (int n = 0; n < nsteps; n++) {
        t = n * time_step;
        update_all(t);
        std::stringstream s;
        s << t << "," 
          << v[0] << "," 
          << v[1] << ","
          << v[2] << ","
          << v[3] << "\n";
        output << s.str();
        }

    file.close();
    return 0;

}