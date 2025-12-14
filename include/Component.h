#ifndef COMPONENT_H
#define COMPONENT_H

#include <string>
#include <vector>

// Enum for component types
enum class ComponentType {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE,
    MOSFET,
    // Digital Logic Gates
    AND_GATE,
    OR_GATE,
    NOT_GATE,
    NAND_GATE,
    NOR_GATE,
    XOR_GATE,
    XNOR_GATE,
    DFF,  // D Flip-Flop
    UNKNOWN
};

class Component {
public:
    // Constructor
    Component(const std::string& name, ComponentType type);
    
    // Setters
    void addNode(const std::string& node);
    void setValue(const std::string& value);
    
    // Getters
    const std::string& getName() const { return m_name; }
    ComponentType getType() const { return m_type; }
    const std::vector<std::string>& getNodes() const { return m_nodes; }
    const std::string& getValue() const { return m_value; }
    
    // Utility
    void print() const;
    static std::string typeToString(ComponentType type);
    
private:
    std::string m_name;                    // Component name (e.g., "R1")
    ComponentType m_type;                  // Type of component
    std::vector<std::string> m_nodes;      // Connected nodes
    std::string m_value;                   // Value (e.g., "10k")
};

#endif // COMPONENT_H