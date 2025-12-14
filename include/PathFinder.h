#ifndef PATH_FINDER_H
#define PATH_FINDER_H

#include <string>
#include <vector>
#include <set>
#include <map>
#include "Circuit.h"

class PathFinder {
public:
    PathFinder(const Circuit& circuit);
    
    // Find path between two nodes using DFS
    std::vector<std::string> findPathDFS(const std::string& start, 
                                         const std::string& end) const;
    
    // Find path between two nodes using BFS (shortest path)
    std::vector<std::string> findPathBFS(const std::string& start, 
                                         const std::string& end) const;
    
    // Find all reachable nodes from a starting node
    std::set<std::string> findReachableNodes(const std::string& start) const;
    
    // Check if circuit is fully connected
    bool isFullyConnected() const;
    
    // Print path
    static void printPath(const std::vector<std::string>& path);
    
private:
    const Circuit& m_circuit;
    std::map<std::string, std::set<std::string>> m_adjacency;
    
    // DFS helper (recursive)
    bool dfsHelper(const std::string& current, 
                   const std::string& target,
                   std::set<std::string>& visited,
                   std::vector<std::string>& path) const;
    
    // Build adjacency map from circuit
    void buildAdjacencyMap();
};

#endif // PATH_FINDER_H