#include <iostream>
#include "CircuitViewer.h"

int main(int argc, char* argv[]) {
    std::cout << "=== EDA Tool GUI v0.1 ===" << std::endl;
    
    CircuitViewer viewer;
    
    if (!viewer.initialize()) {
        std::cerr << "Failed to initialize viewer" << std::endl;
        return 1;
    }
    
    // Load default circuit if provided
    if (argc >= 2) {
        viewer.loadCircuit(argv[1]);
    }
    
    viewer.run();
    viewer.shutdown();
    
    return 0;
}