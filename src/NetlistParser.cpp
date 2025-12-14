#include "NetlistParser.h"
#include <iostream>
#include <sstream>

NetlistParser::NetlistParser() {
}

void NetlistParser::parseLines(const std::vector<std::string>& lines) {
    std::cout << "\n--- Parsing Netlist ---" << std::endl;
    
    for (size_t i = 0; i < lines.size(); ++i) {
        const std::string& line = lines[i];
        
        // Skip empty lines and comments
        if (line.empty() || isComment(line)) {
            continue;
        }
        
        // Skip directives for now
        if (isDirective(line)) {
            std::cout << "Directive: " << line << std::endl;
            continue;
        }
        
        // Parse component lines
        if (isComponent(line)) {
            Component comp = parseComponentLine(line);
            m_components.push_back(comp);
            std::cout << "Parsed component: " << comp.getName() << std::endl;
        }
    }
    
    std::cout << "-----------------------\n" << std::endl;
}

bool NetlistParser::isComment(const std::string& line) const {
    if (line.empty()) return false;
    return line[0] == '*';
}

bool NetlistParser::isDirective(const std::string& line) const {
    if (line.empty()) return false;
    return line[0] == '.';
}

bool NetlistParser::isComponent(const std::string& line) const {
    if (line.empty()) return false;
    char first = line[0];
    // Component lines start with a letter (not . or *)
    return (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z');
}

ComponentType NetlistParser::identifyComponentType(char firstChar) const {
    // SPICE naming convention: first letter indicates type
    // For logic gates, we'll check full name in parseComponentLine
    switch (toupper(firstChar)) {
        case 'R': return ComponentType::RESISTOR;
        case 'C': return ComponentType::CAPACITOR;
        case 'L': return ComponentType::INDUCTOR;
        case 'V': return ComponentType::VOLTAGE_SOURCE;
        case 'I': return ComponentType::CURRENT_SOURCE;
        case 'M': return ComponentType::MOSFET;
        case 'U': return ComponentType::UNKNOWN; // Logic gates (U for IC)
        case 'X': return ComponentType::UNKNOWN; // Generic subcircuit
        default: return ComponentType::UNKNOWN;
    }
}

std::vector<std::string> NetlistParser::tokenize(const std::string& line) const {
    std::vector<std::string> tokens;
    std::istringstream iss(line);
    std::string token;
    
    // Extract words separated by spaces
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    return tokens;
}

Component NetlistParser::parseComponentLine(const std::string& line) {
    std::vector<std::string> tokens = tokenize(line);
    
    if (tokens.empty()) {
        return Component("INVALID", ComponentType::UNKNOWN);
    }
    
    // First token is component name
    std::string name = tokens[0];
    ComponentType type = identifyComponentType(name[0]);
    
    // Check if it's a logic gate (value field contains gate type)
    if (tokens.size() >= 4 && (name[0] == 'U' || name[0] == 'u' || name[0] == 'X' || name[0] == 'x')) {
        std::string gateType = tokens[tokens.size() - 1]; // Last token is gate type
        if (gateType == "AND") type = ComponentType::AND_GATE;
        else if (gateType == "OR") type = ComponentType::OR_GATE;
        else if (gateType == "NOT") type = ComponentType::NOT_GATE;
        else if (gateType == "NAND") type = ComponentType::NAND_GATE;
        else if (gateType == "NOR") type = ComponentType::NOR_GATE;
        else if (gateType == "XOR") type = ComponentType::XOR_GATE;
        else if (gateType == "XNOR") type = ComponentType::XNOR_GATE;
        else if (gateType == "DFF") type = ComponentType::DFF;
    }
    
    Component comp(name, type);
    
    // For standard components: R1 node1 node2 value
    // For logic gates: U1 input1 input2 output AND
    
    if (tokens.size() >= 3) {
        // Add all nodes except the first token (name) and last token (value/type)
        int nodeCount = tokens.size() - 1;
        if (type >= ComponentType::AND_GATE && type <= ComponentType::DFF) {
            nodeCount = tokens.size() - 2; // Exclude gate type
        }
        
        for (int i = 1; i <= nodeCount && i < tokens.size(); i++) {
            comp.addNode(tokens[i]);
        }
    }
    
    if (tokens.size() >= 4) {
        if (type >= ComponentType::AND_GATE && type <= ComponentType::DFF) {
            comp.setValue(tokens[tokens.size() - 1]); // Gate type as value
        } else {
            comp.setValue(tokens[3]);  // Value for regular components
        }
    }
    
    return comp;
}

void NetlistParser::printStatistics() const {
    std::cout << "\n=== Circuit Statistics ===" << std::endl;
    std::cout << "Total components: " << m_components.size() << std::endl;
    
    // Count by type
    int resistors = 0, capacitors = 0, inductors = 0;
    
    for (const auto& comp : m_components) {
        switch (comp.getType()) {
            case ComponentType::RESISTOR: resistors++; break;
            case ComponentType::CAPACITOR: capacitors++; break;
            case ComponentType::INDUCTOR: inductors++; break;
            default: break;
        }
    }
    
    std::cout << "  Resistors: " << resistors << std::endl;
    std::cout << "  Capacitors: " << capacitors << std::endl;
    std::cout << "  Inductors: " << inductors << std::endl;
    std::cout << "==========================\n" << std::endl;
}