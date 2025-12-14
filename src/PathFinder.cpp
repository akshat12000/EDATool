#include "PathFinder.h"
#include <iostream>
#include <queue>
#include <algorithm>

PathFinder::PathFinder(const Circuit& circuit) 
    : m_circuit(circuit) {
    buildAdjacencyMap();
}

void PathFinder::buildAdjacencyMap() {
    // Build adjacency map from circuit components
    for (const auto& comp : m_circuit.getComponents()) {
        const auto& nodes = comp.getNodes();
        
        // Connect all nodes in this component
        if (nodes.size() >= 2) {
            for (size_t i = 0; i < nodes.size(); ++i) {
                for (size_t j = i + 1; j < nodes.size(); ++j) {
                    // Bidirectional connection
                    m_adjacency[nodes[i]].insert(nodes[j]);
                    m_adjacency[nodes[j]].insert(nodes[i]);
                }
            }
        }
    }
}

std::vector<std::string> PathFinder::findPathDFS(const std::string& start, 
                                                  const std::string& end) const {
    std::set<std::string> visited;
    std::vector<std::string> path;
    
    // Check if nodes exist
    if (m_adjacency.find(start) == m_adjacency.end() ||
        m_adjacency.find(end) == m_adjacency.end()) {
        return path;  // Empty path
    }
    
    dfsHelper(start, end, visited, path);
    return path;
}

bool PathFinder::dfsHelper(const std::string& current, 
                           const std::string& target,
                           std::set<std::string>& visited,
                           std::vector<std::string>& path) const {
    // Add current node to path and mark as visited
    path.push_back(current);
    visited.insert(current);
    
    // Check if we reached the target
    if (current == target) {
        return true;
    }
    
    // Explore neighbors
    auto it = m_adjacency.find(current);
    if (it != m_adjacency.end()) {
        for (const auto& neighbor : it->second) {
            // Only visit unvisited nodes
            if (visited.find(neighbor) == visited.end()) {
                if (dfsHelper(neighbor, target, visited, path)) {
                    return true;  // Path found!
                }
            }
        }
    }
    
    // Backtrack - this path didn't work
    path.pop_back();
    return false;
}

std::vector<std::string> PathFinder::findPathBFS(const std::string& start, 
                                                  const std::string& end) const {
    std::vector<std::string> path;
    
    // Check if nodes exist
    if (m_adjacency.find(start) == m_adjacency.end() ||
        m_adjacency.find(end) == m_adjacency.end()) {
        return path;  // Empty path
    }
    
    // BFS data structures
    std::queue<std::string> queue;
    std::set<std::string> visited;
    std::map<std::string, std::string> parent;  // For path reconstruction
    
    // Start BFS
    queue.push(start);
    visited.insert(start);
    parent[start] = "";  // Start has no parent
    
    bool found = false;
    
    while (!queue.empty() && !found) {
        std::string current = queue.front();
        queue.pop();
        
        // Check if we reached target
        if (current == end) {
            found = true;
            break;
        }
        
        // Explore neighbors
        auto it = m_adjacency.find(current);
        if (it != m_adjacency.end()) {
            for (const auto& neighbor : it->second) {
                if (visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    parent[neighbor] = current;
                    queue.push(neighbor);
                }
            }
        }
    }
    
    // Reconstruct path if found
    if (found) {
        std::string current = end;
        while (current != "") {
            path.push_back(current);
            current = parent[current];
        }
        // Reverse to get path from start to end
        std::reverse(path.begin(), path.end());
    }
    
    return path;
}

std::set<std::string> PathFinder::findReachableNodes(const std::string& start) const {
    std::set<std::string> reachable;
    
    if (m_adjacency.find(start) == m_adjacency.end()) {
        return reachable;
    }
    
    // Use BFS to find all reachable nodes
    std::queue<std::string> queue;
    queue.push(start);
    reachable.insert(start);
    
    while (!queue.empty()) {
        std::string current = queue.front();
        queue.pop();
        
        auto it = m_adjacency.find(current);
        if (it != m_adjacency.end()) {
            for (const auto& neighbor : it->second) {
                if (reachable.find(neighbor) == reachable.end()) {
                    reachable.insert(neighbor);
                    queue.push(neighbor);
                }
            }
        }
    }
    
    return reachable;
}

bool PathFinder::isFullyConnected() const {
    if (m_adjacency.empty()) {
        return true;
    }
    
    // Start from any node
    std::string startNode = m_adjacency.begin()->first;
    std::set<std::string> reachable = findReachableNodes(startNode);
    
    // Check if all nodes are reachable
    return reachable.size() == m_adjacency.size();
}

void PathFinder::printPath(const std::vector<std::string>& path) {
    if (path.empty()) {
        std::cout << "No path found" << std::endl;
        return;
    }
    
    std::cout << "Path (" << path.size() << " nodes): ";
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i];
        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
}