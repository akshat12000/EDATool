#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H

#include <string>
#include <fstream>
#include "Circuit.h"
#include "CircuitChecker.h"
#include "PathFinder.h"

class ReportGenerator {
public:
    ReportGenerator(const std::string& outputFile);
    ~ReportGenerator();
    
    // Report sections
    void writeHeader(const std::string& netlistFile);
    void writeStatistics(int totalComponents, int resistors, int capacitors, int inductors);
    void writeNodeList(const Circuit& circuit);
    void writeConnectivity(const Circuit& circuit);
    void writeCheckResults(const std::vector<CheckResult>& results);
    void writePathAnalysis(const PathFinder& pathFinder, const Circuit& circuit);
    void writeFooter();
    
    // Check if file is open
    bool isOpen() const { return m_file.is_open(); }
    
private:
    std::ofstream m_file;
    
    // Helper methods
    void writeLine(const std::string& line);
    void writeSeparator();
    void writeEmptyLine();
};

#endif // REPORT_GENERATOR_H