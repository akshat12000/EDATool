#ifndef NETLIST_READER_H
#define NETLIST_READER_H

#include <string>
#include <vector>

class NetlistReader {
public:
    // Constructor
    NetlistReader(const std::string& filename);
    
    // Read the entire file
    bool readFile();
    
    // Get all lines from the file
    const std::vector<std::string>& getLines() const;
    
    // Print file contents (for debugging)
    void printContents() const;
    
private:
    std::string m_filename;
    std::vector<std::string> m_lines;
};

#endif // NETLIST_READER_H