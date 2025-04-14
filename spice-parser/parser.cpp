#include <iostream>
#include <fstream>
#include "component.h"
#include <unordered_map>
#include <vector>
#include <sstream>
#include <memory>


// reference: https://web.stanford.edu/class/ee133/handouts/general/spice_ref.pdf

std::unordered_map<int, Node*> nodes;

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

    if (tokens[0][0] == 'V') {
        // voltage source: Vname N+ N- <DC=DCValue>
        //TODO: add AC support
        if (tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }

        auto v = std::make_unique<VoltageSource>(std::stod(tokens[3]));
        v->setName(tokens[0]);
        componentPtr = std::move(v);
    } else if (tokens[0][0] == 'I') {
        // current source: Iname N+ N- <DC=DCValue>
        if (tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }

        auto c = std::make_unique<CurrentSource>(std::stod(tokens[3]));
        c->setName(tokens[0]);
        componentPtr = std::move(c);
    } else if (tokens[0][0] == 'R') {
        // resistor: Rname N+ N- Value
        if (tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }

        auto r = std::make_unique<Resistor>(std::stod(tokens[3]));
        r->setName(tokens[0]);
        componentPtr = std::move(r);
    } else if (tokens[0][0] == 'C') {
        // capacitor: Cname N+ N- Value <IC=Initial Condition>

        if (tokens.size() != 5 && tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }

        auto c = std::make_unique<Capacitor>(std::stod(tokens[3]));
        c->setName(tokens[0]);
        if (tokens.size() == 5) {
            c->setInitialCondition(std::stod(tokens[4]));
        } 

        componentPtr = std::move(c);
    } else if (tokens[0][0] == 'L') {
        // inductor: Lname N+ N- Value <IC=Initial Condition>
        if (tokens.size() != 5 && tokens.size() != 4) {
            std::cout << "Error: " << line << std::endl;
            return;
        }

        auto l = std::make_unique<Inductor>(std::stod(tokens[3]));
        l->setName(tokens[0]);
        if (tokens.size() == 5) {
            l->setInitialCondition(std::stod(tokens[4]));
        } 

        componentPtr = std::move(l);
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
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    std::string input_file = argv[1];
    std::ifstream file(input_file);
    if (!file.is_open()) {
        std::cerr << "File cannot be opened: " << input_file << std::endl;
        return 1;
    }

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