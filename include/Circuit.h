#ifndef CIRCUIT_H
#define CIRCUIT_H

#include <string>
#include <vector>
#include <set>
#include <map>
#include "Component.h"

class Circuit {
public:
    Circuit();
    
    // Add components
    void addComponent(const Component& comp);
    
    // Analyze the circuit
    void analyze();
    
    // Get all unique nodes
    const std::set<std::string>& getNodes() const { return m_nodes; }
    
    // Get components connected to a node
    std::vector<Component> getComponentsAtNode(const std::string& node) const;

    // Get all components
    const std::vector<Component>& getComponents() const { return m_components; }

    // Print circuit information
    void printNodeList() const;
    void printConnectivity() const;
    
private:
    std::vector<Component> m_components;
    std::set<std::string> m_nodes;  // Set ensures unique nodes
    
    // Adjacency map: node -> list of connected nodes
    std::map<std::string, std::set<std::string>> m_adjacency;
    
    // Helper functions
    void extractNodes();
    void buildConnectivityGraph();
};

#endif // CIRCUIT_H