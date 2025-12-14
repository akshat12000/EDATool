#include "Circuit.h"
#include <iostream>
#include <algorithm>

Circuit::Circuit() {
}

void Circuit::addComponent(const Component& comp) {
    m_components.push_back(comp);
}

void Circuit::analyze() {
    std::cout << "\n--- Analyzing Circuit ---" << std::endl;
    
    extractNodes();
    buildConnectivityGraph();
    
    std::cout << "Analysis complete!" << std::endl;
    std::cout << "Found " << m_nodes.size() << " unique nodes" << std::endl;
    std::cout << "-------------------------\n" << std::endl;
}

void Circuit::extractNodes() {
    // Clear existing data
    m_nodes.clear();
    
    // Iterate through all components and collect nodes
    for (const auto& comp : m_components) {
        const auto& nodes = comp.getNodes();
        for (const auto& node : nodes) {
            m_nodes.insert(node);  // Set automatically handles duplicates
        }
    }
}

void Circuit::buildConnectivityGraph() {
    // Clear existing adjacency data
    m_adjacency.clear();
    
    // For each component, connect its nodes
    for (const auto& comp : m_components) {
        const auto& nodes = comp.getNodes();
        
        // For a 2-terminal component, nodes[0] connects to nodes[1]
        if (nodes.size() >= 2) {
            std::string node1 = nodes[0];
            std::string node2 = nodes[1];
            
            // Add bidirectional connections
            m_adjacency[node1].insert(node2);
            m_adjacency[node2].insert(node1);
        }
    }
}

std::vector<Component> Circuit::getComponentsAtNode(const std::string& node) const {
    std::vector<Component> result;
    
    for (const auto& comp : m_components) {
        const auto& nodes = comp.getNodes();
        
        // Check if this node is in the component's node list
        if (std::find(nodes.begin(), nodes.end(), node) != nodes.end()) {
            result.push_back(comp);
        }
    }
    
    return result;
}

void Circuit::printNodeList() const {
    std::cout << "\n=== Node List ===" << std::endl;
    std::cout << "Total nodes: " << m_nodes.size() << std::endl;
    
    for (const auto& node : m_nodes) {
        std::cout << "  - " << node << std::endl;
    }
    
    std::cout << "=================\n" << std::endl;
}

void Circuit::printConnectivity() const {
    std::cout << "\n=== Node Connectivity ===" << std::endl;
    
    for (const auto& node : m_nodes) {
        std::cout << "Node: " << node << std::endl;
        
        // Show connected components
        auto components = getComponentsAtNode(node);
        std::cout << "  Components (" << components.size() << "): ";
        for (const auto& comp : components) {
            std::cout << comp.getName() << " ";
        }
        std::cout << std::endl;
        
        // Show connected nodes
        auto it = m_adjacency.find(node);
        if (it != m_adjacency.end()) {
            std::cout << "  Connected to: ";
            for (const auto& connectedNode : it->second) {
                std::cout << connectedNode << " ";
            }
            std::cout << std::endl;
        }
        
        std::cout << std::endl;
    }
    
    std::cout << "=========================\n" << std::endl;
}