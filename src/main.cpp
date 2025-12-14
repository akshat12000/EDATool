#include <iostream>
#include <string>
#include "NetlistReader.h"
#include "NetlistParser.h"
#include "Circuit.h"
#include "CircuitChecker.h"
#include "PathFinder.h"
#include "ReportGenerator.h"

int main(int argc, char* argv[]) {
    std::cout << "=== EDA Tool v0.1 ===" << std::endl;
    std::cout << "Electronic Design Automation Tool" << std::endl;
    
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <netlist_file> [report_file]" << std::endl;
        std::cout << "  netlist_file: Input SPICE netlist" << std::endl;
        std::cout << "  report_file:  Optional output report (default: report.txt)" << std::endl;
        return 1;
    }
    
    std::string netlistFile = argv[1];
    std::string reportFile = (argc >= 3) ? argv[2] : "report.txt";
    
    std::cout << "Loading netlist: " << netlistFile << std::endl;
    
    // Read file
    NetlistReader reader(netlistFile);
    if (!reader.readFile()) {
        std::cerr << "Failed to read netlist file!" << std::endl;
        return 1;
    }
    
    // Parse components
    NetlistParser parser;
    parser.parseLines(reader.getLines());
    parser.printStatistics();
    
    // Count component types for report
    int resistors = 0, capacitors = 0, inductors = 0;
    for (const auto& comp : parser.getComponents()) {
        switch (comp.getType()) {
            case ComponentType::RESISTOR: resistors++; break;
            case ComponentType::CAPACITOR: capacitors++; break;
            case ComponentType::INDUCTOR: inductors++; break;
            default: break;
        }
    }
    
    // Build circuit
    Circuit circuit;
    for (const auto& comp : parser.getComponents()) {
        circuit.addComponent(comp);
    }
    
    // Analyze circuit
    circuit.analyze();
    circuit.printNodeList();
    circuit.printConnectivity();
    
    // Run design rule checks
    CircuitChecker checker(circuit);
    checker.runAllChecks();
    checker.printCheckSummary();
    
    // Path finding
    std::cout << "\n=== Path Finding ===" << std::endl;
    PathFinder pathFinder(circuit);
    
    if (pathFinder.isFullyConnected()) {
        std::cout << "Circuit is fully connected!" << std::endl;
    } else {
        std::cout << "WARNING: Circuit has disconnected sections!" << std::endl;
    }
    
    const auto& nodes = circuit.getNodes();
    if (nodes.size() >= 2) {
        auto it = nodes.begin();
        std::string node1 = *it;
        ++it;
        std::string node2 = *it;
        
        std::cout << "\nFinding path from " << node1 << " to " << node2 << std::endl;
        
        std::cout << "  DFS: ";
        auto pathDFS = pathFinder.findPathDFS(node1, node2);
        PathFinder::printPath(pathDFS);
        
        std::cout << "  BFS: ";
        auto pathBFS = pathFinder.findPathBFS(node1, node2);
        PathFinder::printPath(pathBFS);
    }
    std::cout << "====================\n" << std::endl;
    
    // Generate report
    std::cout << "\n=== Generating Report ===" << std::endl;
    ReportGenerator report(reportFile);
    
    if (report.isOpen()) {
        report.writeHeader(netlistFile);
        report.writeStatistics(parser.getComponents().size(), 
                              resistors, capacitors, inductors);
        report.writeNodeList(circuit);
        report.writeConnectivity(circuit);
        report.writeCheckResults(checker.getResults());
        report.writePathAnalysis(pathFinder, circuit);
        report.writeFooter();
    }
    std::cout << "=========================\n" << std::endl;
    
    std::cout << "Analysis complete!" << std::endl;
    
    return 0;
}