#ifndef LOGIC_SIMULATOR_H
#define LOGIC_SIMULATOR_H

#include <string>
#include <map>
#include <vector>
#include "Circuit.h"

// Signal waveform data
struct SignalWaveform {
    std::string name;
    std::vector<int> values; // 0 or 1 for each time step
};

class LogicSimulator {
public:
    LogicSimulator(const Circuit& circuit);
    
    // Run simulation for specified time steps
    void simulate(int timesteps);
    
    // Set input signal pattern
    void setInputPattern(const std::string& nodeName, const std::vector<int>& pattern);
    
    // Get waveforms for all signals
    const std::vector<SignalWaveform>& getWaveforms() const { return m_waveforms; }
    
    // Get specific signal waveform
    const SignalWaveform* getWaveform(const std::string& signalName) const;
    
private:
    const Circuit& m_circuit;
    std::map<std::string, std::vector<int>> m_node_values;
    std::vector<SignalWaveform> m_waveforms;
    std::map<std::string, std::vector<int>> m_input_patterns;
    
    // Evaluate logic gate
    int evaluateGate(ComponentType type, const std::vector<int>& inputs);
    
    // Get current value of a node
    int getNodeValue(const std::string& node, int timestep);
};

#endif // LOGIC_SIMULATOR_H
