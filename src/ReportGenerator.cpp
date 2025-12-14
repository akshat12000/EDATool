#include "ReportGenerator.h"
#include <iostream>
#include <ctime>

ReportGenerator::ReportGenerator(const std::string& outputFile) {
    m_file.open(outputFile);
    
    if (!m_file.is_open()) {
        std::cerr << "Error: Could not create report file: " << outputFile << std::endl;
    } else {
        std::cout << "Generating report: " << outputFile << std::endl;
    }
}

ReportGenerator::~ReportGenerator() {
    if (m_file.is_open()) {
        m_file.close();
    }
}

void ReportGenerator::writeHeader(const std::string& netlistFile) {
    writeSeparator();
    writeLine("    EDA TOOL ANALYSIS REPORT");
    writeSeparator();
    
    // Get current date/time
    time_t now = time(0);
    char* dt = ctime(&now);
    
    writeLine("Generated: " + std::string(dt));
    writeLine("Netlist File: " + netlistFile);
    writeEmptyLine();
}

void ReportGenerator::writeStatistics(int totalComponents, int resistors, 
                                      int capacitors, int inductors) {
    writeSeparator();
    writeLine("COMPONENT STATISTICS");
    writeSeparator();
    
    writeLine("Total Components: " + std::to_string(totalComponents));
    writeLine("  Resistors:      " + std::to_string(resistors));
    writeLine("  Capacitors:     " + std::to_string(capacitors));
    writeLine("  Inductors:      " + std::to_string(inductors));
    writeEmptyLine();
}

void ReportGenerator::writeNodeList(const Circuit& circuit) {
    writeSeparator();
    writeLine("NODE LIST");
    writeSeparator();
    
    const auto& nodes = circuit.getNodes();
    writeLine("Total Nodes: " + std::to_string(nodes.size()));
    writeEmptyLine();
    
    for (const auto& node : nodes) {
        writeLine("  - " + node);
    }
    writeEmptyLine();
}

void ReportGenerator::writeConnectivity(const Circuit& circuit) {
    writeSeparator();
    writeLine("NODE CONNECTIVITY ANALYSIS");
    writeSeparator();
    
    const auto& nodes = circuit.getNodes();
    
    for (const auto& node : nodes) {
        writeLine("Node: " + node);
        
        auto components = circuit.getComponentsAtNode(node);
        m_file << "  Connected Components (" << components.size() << "): ";
        for (const auto& comp : components) {
            m_file << comp.getName() << " ";
        }
        m_file << std::endl;
        
        writeEmptyLine();
    }
}

void ReportGenerator::writeCheckResults(const std::vector<CheckResult>& results) {
    writeSeparator();
    writeLine("DESIGN RULE CHECK RESULTS");
    writeSeparator();
    
    int passed = 0;
    int warnings = 0;
    
    for (const auto& result : results) {
        if (result.passed) {
            passed++;
        } else {
            warnings++;
        }
        
        writeLine("[" + std::string(result.passed ? "PASS" : "WARN") + "] " + result.message);
        
        for (const auto& detail : result.details) {
            writeLine("    " + detail);
        }
        writeEmptyLine();
    }
    
    writeLine("Summary:");
    writeLine("  Total Checks: " + std::to_string(results.size()));
    writeLine("  Passed:       " + std::to_string(passed));
    writeLine("  Warnings:     " + std::to_string(warnings));
    writeEmptyLine();
}

void ReportGenerator::writePathAnalysis(const PathFinder& pathFinder, 
                                        const Circuit& circuit) {
    writeSeparator();
    writeLine("PATH ANALYSIS");
    writeSeparator();
    
    if (pathFinder.isFullyConnected()) {
        writeLine("Status: Circuit is FULLY CONNECTED");
    } else {
        writeLine("Status: WARNING - Circuit has DISCONNECTED sections!");
    }
    
    writeEmptyLine();
    
    // Sample path between first two nodes
    const auto& nodes = circuit.getNodes();
    if (nodes.size() >= 2) {
        auto it = nodes.begin();
        std::string node1 = *it;
        ++it;
        std::string node2 = *it;
        
        writeLine("Sample Path Analysis: " + node1 + " to " + node2);
        
        auto pathDFS = pathFinder.findPathDFS(node1, node2);
        m_file << "  DFS Path: ";
        if (pathDFS.empty()) {
            m_file << "No path found" << std::endl;
        } else {
            for (size_t i = 0; i < pathDFS.size(); ++i) {
                m_file << pathDFS[i];
                if (i < pathDFS.size() - 1) m_file << " -> ";
            }
            m_file << std::endl;
        }
        
        auto pathBFS = pathFinder.findPathBFS(node1, node2);
        m_file << "  BFS Path: ";
        if (pathBFS.empty()) {
            m_file << "No path found" << std::endl;
        } else {
            for (size_t i = 0; i < pathBFS.size(); ++i) {
                m_file << pathBFS[i];
                if (i < pathBFS.size() - 1) m_file << " -> ";
            }
            m_file << std::endl;
        }
    }
    
    writeEmptyLine();
}

void ReportGenerator::writeFooter() {
    writeSeparator();
    writeLine("END OF REPORT");
    writeSeparator();
    
    std::cout << "Report generation complete!" << std::endl;
}

void ReportGenerator::writeLine(const std::string& line) {
    m_file << line << std::endl;
}

void ReportGenerator::writeSeparator() {
    m_file << "========================================" << std::endl;
}

void ReportGenerator::writeEmptyLine() {
    m_file << std::endl;
}