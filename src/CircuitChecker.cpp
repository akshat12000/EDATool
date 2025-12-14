#include "CircuitChecker.h"
#include <iostream>

CircuitChecker::CircuitChecker(const Circuit& circuit) 
    : m_circuit(circuit) {
}

void CircuitChecker::runAllChecks() {
    std::cout << "\n=== Running Design Rule Checks ===" << std::endl;
    
    m_results.clear();
    
    // Run each check
    addResult(checkFloatingNodes());
    addResult(checkIsolatedNodes());
    addResult(checkNodeFanout());
    
    std::cout << "===================================\n" << std::endl;
}

CheckResult CircuitChecker::checkFloatingNodes() {
    CheckResult result;
    result.passed = true;
    result.message = "Floating Node Check";
    
    // A floating node has only one component connected
    for (const auto& node : m_circuit.getNodes()) {
        auto components = m_circuit.getComponentsAtNode(node);
        
        if (components.size() == 1) {
            result.passed = false;
            result.details.push_back("Node '" + node + 
                "' has only 1 component (potential floating node)");
        }
    }
    
    if (result.passed) {
        result.details.push_back("All nodes have multiple connections");
    }
    
    return result;
}

CheckResult CircuitChecker::checkIsolatedNodes() {
    CheckResult result;
    result.passed = true;
    result.message = "Isolated Node Check";
    
    // An isolated node has no components
    for (const auto& node : m_circuit.getNodes()) {
        auto components = m_circuit.getComponentsAtNode(node);
        
        if (components.empty()) {
            result.passed = false;
            result.details.push_back("Node '" + node + 
                "' has no components (isolated)");
        }
    }
    
    if (result.passed) {
        result.details.push_back("No isolated nodes found");
    }
    
    return result;
}

CheckResult CircuitChecker::checkNodeFanout() {
    CheckResult result;
    result.passed = true;
    result.message = "Node Fanout Check";
    
    const int MAX_FANOUT = 10;  // Arbitrary limit for this example
    
    for (const auto& node : m_circuit.getNodes()) {
        auto components = m_circuit.getComponentsAtNode(node);
        
        if (components.size() > MAX_FANOUT) {
            result.passed = false;
            result.details.push_back("Node '" + node + 
                "' has high fanout: " + std::to_string(components.size()) + 
                " components");
        }
    }
    
    if (result.passed) {
        result.details.push_back("All nodes within fanout limits");
    }
    
    return result;
}

void CircuitChecker::addResult(const CheckResult& result) {
    m_results.push_back(result);
    
    // Print immediately
    std::cout << "\n[" << (result.passed ? "PASS" : "WARN") << "] " 
              << result.message << std::endl;
    
    for (const auto& detail : result.details) {
        std::cout << "  - " << detail << std::endl;
    }
}

void CircuitChecker::printCheckSummary() const {
    std::cout << "\n=== Check Summary ===" << std::endl;
    
    int passed = 0;
    int warnings = 0;
    
    for (const auto& result : m_results) {
        if (result.passed) {
            passed++;
        } else {
            warnings++;
        }
    }
    
    std::cout << "Total checks: " << m_results.size() << std::endl;
    std::cout << "Passed: " << passed << std::endl;
    std::cout << "Warnings: " << warnings << std::endl;
    std::cout << "=====================\n" << std::endl;
}