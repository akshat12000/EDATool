#ifndef CIRCUIT_CHECKER_H
#define CIRCUIT_CHECKER_H

#include <string>
#include <vector>
#include "Circuit.h"

// Structure to hold check results
struct CheckResult {
    bool passed;
    std::string message;
    std::vector<std::string> details;
};

class CircuitChecker {
public:
    CircuitChecker(const Circuit& circuit);
    
    // Run all checks
    void runAllChecks();
    
    // Individual checks
    CheckResult checkFloatingNodes();
    CheckResult checkIsolatedNodes();
    CheckResult checkNodeFanout();
    
    // Print summary
    void printCheckSummary() const;

    // Get all results
    const std::vector<CheckResult>& getResults() const { return m_results; }
    
private:
    const Circuit& m_circuit;
    std::vector<CheckResult> m_results;
    
    // Helper to add result
    void addResult(const CheckResult& result);
};

#endif // CIRCUIT_CHECKER_H