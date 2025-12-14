#include "Component.h"
#include <iostream>

Component::Component(const std::string& name, ComponentType type)
    : m_name(name), m_type(type) {
}

void Component::addNode(const std::string& node) {
    m_nodes.push_back(node);
}

void Component::setValue(const std::string& value) {
    m_value = value;
}

void Component::print() const {
    std::cout << "Component: " << m_name 
              << " (Type: " << typeToString(m_type) << ")" << std::endl;
    std::cout << "  Nodes: ";
    for (const auto& node : m_nodes) {
        std::cout << node << " ";
    }
    std::cout << std::endl;
    std::cout << "  Value: " << m_value << std::endl;
}

std::string Component::typeToString(ComponentType type) {
    switch (type) {
        case ComponentType::RESISTOR: return "Resistor";
        case ComponentType::CAPACITOR: return "Capacitor";
        case ComponentType::INDUCTOR: return "Inductor";
        case ComponentType::VOLTAGE_SOURCE: return "Voltage Source";
        case ComponentType::CURRENT_SOURCE: return "Current Source";
        case ComponentType::MOSFET: return "MOSFET";
        case ComponentType::AND_GATE: return "AND Gate";
        case ComponentType::OR_GATE: return "OR Gate";
        case ComponentType::NOT_GATE: return "NOT Gate";
        case ComponentType::NAND_GATE: return "NAND Gate";
        case ComponentType::NOR_GATE: return "NOR Gate";
        case ComponentType::XOR_GATE: return "XOR Gate";
        case ComponentType::XNOR_GATE: return "XNOR Gate";
        case ComponentType::DFF: return "D Flip-Flop";
        default: return "Unknown";
    }
}