#include "LogicSimulator.h"
#include <iostream>
#include <algorithm>

LogicSimulator::LogicSimulator(const Circuit& circuit) 
    : m_circuit(circuit) {
}

void LogicSimulator::setInputPattern(const std::string& nodeName, const std::vector<int>& pattern) {
    m_input_patterns[nodeName] = pattern;
    std::cout << "Set input pattern for " << nodeName << std::endl;
}

void LogicSimulator::simulate(int timesteps) {
    std::cout << "\n=== Running Logic Simulation ===" << std::endl;
    std::cout << "Timesteps: " << timesteps << std::endl;
    
    m_node_values.clear();
    m_waveforms.clear();
    
    // Initialize all nodes to 0
    for (const auto& node : m_circuit.getNodes()) {
        m_node_values[node] = std::vector<int>(timesteps, 0);
    }
    
    // Set input patterns
    for (const auto& pair : m_input_patterns) {
        const std::string& node = pair.first;
        const std::vector<int>& pattern = pair.second;
        
        for (int t = 0; t < timesteps && t < pattern.size(); t++) {
            m_node_values[node][t] = pattern[t];
        }
    }
    
    // Simulate each timestep
    for (int t = 0; t < timesteps; t++) {
        // Evaluate all gates
        for (const auto& comp : m_circuit.getComponents()) {
            if (comp.getType() >= ComponentType::AND_GATE && 
                comp.getType() <= ComponentType::DFF) {
                
                const auto& nodes = comp.getNodes();
                if (nodes.size() < 2) continue;
                
                // Collect input values
                std::vector<int> inputs;
                for (size_t i = 0; i < nodes.size() - 1; i++) {
                    inputs.push_back(getNodeValue(nodes[i], t));
                }
                
                // Evaluate gate
                int output = evaluateGate(comp.getType(), inputs);
                
                // Set output node
                std::string outputNode = nodes[nodes.size() - 1];
                m_node_values[outputNode][t] = output;
            }
        }
    }
    
    // Build waveforms
    for (const auto& pair : m_node_values) {
        SignalWaveform waveform;
        waveform.name = pair.first;
        waveform.values = pair.second;
        m_waveforms.push_back(waveform);
    }
    
    std::cout << "Simulation complete! Generated " << m_waveforms.size() 
              << " waveforms" << std::endl;
    std::cout << "================================\n" << std::endl;
}

int LogicSimulator::evaluateGate(ComponentType type, const std::vector<int>& inputs) {
    if (inputs.empty()) return 0;
    
    switch (type) {
        case ComponentType::AND_GATE: {
            for (int val : inputs) {
                if (val == 0) return 0;
            }
            return 1;
        }
        case ComponentType::OR_GATE: {
            for (int val : inputs) {
                if (val == 1) return 1;
            }
            return 0;
        }
        case ComponentType::NOT_GATE:
            return inputs[0] == 0 ? 1 : 0;
            
        case ComponentType::NAND_GATE: {
            for (int val : inputs) {
                if (val == 0) return 1;
            }
            return 0;
        }
        case ComponentType::NOR_GATE: {
            for (int val : inputs) {
                if (val == 1) return 0;
            }
            return 1;
        }
        case ComponentType::XOR_GATE: {
            int result = 0;
            for (int val : inputs) {
                result ^= val;
            }
            return result;
        }
        case ComponentType::XNOR_GATE: {
            int result = 0;
            for (int val : inputs) {
                result ^= val;
            }
            return result == 0 ? 1 : 0;
        }
        default:
            return 0;
    }
}

int LogicSimulator::getNodeValue(const std::string& node, int timestep) {
    auto it = m_node_values.find(node);
    if (it != m_node_values.end() && timestep < it->second.size()) {
        return it->second[timestep];
    }
    return 0;
}

const SignalWaveform* LogicSimulator::getWaveform(const std::string& signalName) const {
    for (const auto& waveform : m_waveforms) {
        if (waveform.name == signalName) {
            return &waveform;
        }
    }
    return nullptr;
}
