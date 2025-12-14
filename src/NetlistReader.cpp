#include "NetlistReader.h"
#include <iostream>
#include <fstream>

NetlistReader::NetlistReader(const std::string& filename) 
    : m_filename(filename) {
    // Constructor initializer list - efficient way to initialize members
}

bool NetlistReader::readFile() {
    std::ifstream file(m_filename);
    
    // Check if file opened successfully
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << m_filename << std::endl;
        return false;
    }
    
    std::string line;
    // Read file line by line
    while (std::getline(file, line)) {
        m_lines.push_back(line);
    }
    
    file.close();
    
    std::cout << "Successfully read " << m_lines.size() << " lines" << std::endl;
    return true;
}

const std::vector<std::string>& NetlistReader::getLines() const {
    return m_lines;
}

void NetlistReader::printContents() const {
    std::cout << "\n--- Netlist Contents ---" << std::endl;
    for (size_t i = 0; i < m_lines.size(); ++i) {
        std::cout << "Line " << (i + 1) << ": " << m_lines[i] << std::endl;
    }
    std::cout << "------------------------\n" << std::endl;
}