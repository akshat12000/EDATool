#ifndef CIRCUIT_VIEWER_H
#define CIRCUIT_VIEWER_H

#include <string>
#include <map>
#include <vector>
#include "Circuit.h"
#include "TextureManager.h"

// Forward declarations for ImGui types
struct ImDrawList;
struct ImVec2;

// 2D position for node visualization
struct NodePosition {
    float x;
    float y;
};

// Pin/Terminal definition for components
struct Pin {
    std::string node_name;  // Which circuit node connects here
    float x_offset;         // Offset from component center
    float y_offset;
    bool is_input;
};

// Component position for grid-based layout with pins
struct ComponentPosition {
    float x;              // Canvas position
    float y;
    int grid_col;         // Grid coordinates
    int grid_row;
    std::vector<Pin> pins; // Connection pins for this component
};

class CircuitViewer {
public:
    CircuitViewer();
    ~CircuitViewer();
    
    // Initialize GLFW and ImGui
    bool initialize();
    
    // Main render loop
    void run();
    
    // Load a circuit
    bool loadCircuit(const std::string& filename);
    
    // Cleanup
    void shutdown();
    
private:
    // GUI state
    bool m_show_demo_window;
    bool m_show_circuit_window;
    bool m_show_components_window;
    bool m_show_checks_window;
    bool m_show_waveform_window;
    bool m_show_file_dialog;
    
    // Circuit data
    Circuit* m_circuit;
    std::string m_loaded_file;
    
    // Simulation
    class LogicSimulator* m_simulator;
    
    // Node positions for visualization
    std::map<std::string, NodePosition> m_node_positions;
    
    // Component positions for visualization
    std::map<std::string, ComponentPosition> m_component_positions;
    
    // Texture manager for component symbols
    TextureManager* m_texture_manager;
    
    // GUI rendering functions
    void renderMenuBar();
    void renderCircuitGraph();
    void renderComponentsList();
    void renderChecksPanel();
    void renderWaveformViewer();
    void renderFileDialog();
    
    // Simulation
    void runSimulation();
    
    // Helper functions
    void calculateNodePositions();
    void drawComponentPins(ImDrawList* draw_list, ImVec2 canvas_offset, const ComponentPosition& comp_pos);
    void drawWireSegment(ImDrawList* draw_list, ImVec2 start, ImVec2 end, bool is_output);
    void drawConnectionDot(ImDrawList* draw_list, ImVec2 pos, bool is_junction);
    
    // Component symbol drawing
    void drawResistor(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label);
    void drawCapacitor(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label);
    void drawInductor(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label);
    void drawVoltageSource(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label);
    void drawLogicGate(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label, ComponentType type);
    void drawWire(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2);
    
    // Helper to get component midpoint
    ImVec2 lerp(ImVec2 a, ImVec2 b, float t);
    void openFileDialog();
    
    // GLFW window
    void* m_window;  // GLFWwindow* (void* to avoid including GLFW in header)
};

#endif // CIRCUIT_VIEWER_H