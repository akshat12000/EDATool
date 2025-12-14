#ifndef NETLIST_PARSER_H
#define NETLIST_PARSER_H

#include <string>
#include <vector>
#include "Component.h"

class NetlistParser {
public:
    NetlistParser();
    
    // Parse lines and extract components
    void parseLines(const std::vector<std::string>& lines);
    
    // Get parsed components
    const std::vector<Component>& getComponents() const { return m_components; }
    
    // Print statistics
    void printStatistics() const;
    
private:
    std::vector<Component> m_components;
    
    // Helper functions
    bool isComment(const std::string& line) const;
    bool isDirective(const std::string& line) const;
    bool isComponent(const std::string& line) const;
    
    ComponentType identifyComponentType(char firstChar) const;
    std::vector<std::string> tokenize(const std::string& line) const;
    Component parseComponentLine(const std::string& line);
};

#endif // NETLIST_PARSER_H