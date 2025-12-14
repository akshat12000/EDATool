#include "CircuitViewer.h"
#include "NetlistReader.h"
#include "NetlistParser.h"
#include "CircuitChecker.h"
#include "LogicSimulator.h"
#include <iostream>
#include <cmath>
#include "stb_image.h"

// ImGui includes
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

// OpenGL includes
#include <GL/glew.h>
#include <GLFW/glfw3.h>

CircuitViewer::CircuitViewer() 
    : m_show_demo_window(false),
      m_show_circuit_window(true),
      m_show_components_window(true),
      m_show_checks_window(true),
      m_circuit(nullptr),
      m_window(nullptr),
      m_texture_manager(nullptr),
      m_simulator(nullptr),
      m_show_waveform_window(false),
      m_show_file_dialog(false) {
}

CircuitViewer::~CircuitViewer() {
    if (m_circuit) {
        delete m_circuit;
    }
    if (m_texture_manager) {
        delete m_texture_manager;
    }
    if (m_simulator) {
        delete m_simulator;
    }
}

bool CircuitViewer::initialize() {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    // GL 3.3 + GLSL 330
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    // Create window
    GLFWwindow* window = glfwCreateWindow(1280, 720, "EDA Tool - Circuit Viewer", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    
    m_window = window;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync
    
    // Set window icon
    GLFWimage icon;
    icon.pixels = stbi_load("assets/icon.png", &icon.width, &icon.height, nullptr, 4);
    if (icon.pixels) {
        glfwSetWindowIcon(window, 1, &icon);
        stbi_image_free(icon.pixels);
    }
    
    // Initialize GLEW
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return false;
    }
    
    // Setup ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // Setup ImGui style
    ImGui::StyleColorsDark();
    
    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    // Create texture manager and load component symbols
    m_texture_manager = new TextureManager();
    
    // Load component textures
    m_texture_manager->loadTexture("resistor", "assets/symbols/resistor.png");
    m_texture_manager->loadTexture("capacitor", "assets/symbols/capacitor.png");
    m_texture_manager->loadTexture("inductor", "assets/symbols/inductor.png");
    m_texture_manager->loadTexture("vsource", "assets/symbols/vsource.png");
    
    // Load logic gate textures
    m_texture_manager->loadTexture("and_gate", "assets/symbols/and_gate.png");
    m_texture_manager->loadTexture("or_gate", "assets/symbols/or_gate.png");
    m_texture_manager->loadTexture("not_gate", "assets/symbols/not_gate.png");
    m_texture_manager->loadTexture("nand_gate", "assets/symbols/nand_gate.png");
    m_texture_manager->loadTexture("nor_gate", "assets/symbols/nor_gate.png");
    m_texture_manager->loadTexture("xor_gate", "assets/symbols/xor_gate.png");
    m_texture_manager->loadTexture("xnor_gate", "assets/symbols/xnor_gate.png");
    m_texture_manager->loadTexture("dff", "assets/symbols/dff.png");
    
    std::cout << "GUI initialized successfully!" << std::endl;
    return true;
}

void CircuitViewer::run() {
    GLFWwindow* window = static_cast<GLFWwindow*>(m_window);
    
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // Render GUI
        renderMenuBar();
        
        if (m_show_circuit_window) {
            renderCircuitGraph();
        }
        
        if (m_show_components_window && m_circuit) {
            renderComponentsList();
        }
        
        if (m_show_checks_window && m_circuit) {
            renderChecksPanel();
        }
        
        if (m_show_waveform_window && m_simulator) {
            renderWaveformViewer();
        }
        
        // Render file dialog
        renderFileDialog();
        
        if (m_show_demo_window) {
            ImGui::ShowDemoWindow(&m_show_demo_window);
        }
        
        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        glfwSwapBuffers(window);
    }
}

bool CircuitViewer::loadCircuit(const std::string& filename) {
    std::cout << "Loading circuit: " << filename << std::endl;
    
    // Read netlist
    NetlistReader reader(filename);
    if (!reader.readFile()) {
        std::cerr << "Failed to read netlist" << std::endl;
        return false;
    }
    
    // Parse components
    NetlistParser parser;
    parser.parseLines(reader.getLines());
    
    // Clean up old simulator and close waveform window
    if (m_simulator) {
        delete m_simulator;
        m_simulator = nullptr;
    }
    m_show_waveform_window = false;
    
    // Build circuit
    if (m_circuit) {
        delete m_circuit;
    }
    
    m_circuit = new Circuit();
    for (const auto& comp : parser.getComponents()) {
        m_circuit->addComponent(comp);
    }
    
    m_circuit->analyze();
    m_loaded_file = filename;
    
    // Calculate positions for visualization
    calculateNodePositions();
    
    std::cout << "Circuit loaded successfully!" << std::endl;
    return true;
}

void CircuitViewer::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    if (m_window) {
        glfwDestroyWindow(static_cast<GLFWwindow*>(m_window));
    }
    glfwTerminate();
}

void CircuitViewer::renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Open Circuit...")) {
                openFileDialog();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) {
                glfwSetWindowShouldClose(static_cast<GLFWwindow*>(m_window), true);
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Circuit Graph", NULL, &m_show_circuit_window);
            ImGui::MenuItem("Components", NULL, &m_show_components_window);
            ImGui::MenuItem("Checks", NULL, &m_show_checks_window);
            ImGui::MenuItem("Waveform Viewer", NULL, &m_show_waveform_window);
            ImGui::Separator();
            ImGui::MenuItem("ImGui Demo", NULL, &m_show_demo_window);
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Simulation")) {
            if (ImGui::MenuItem("Run Logic Simulation", NULL, false, m_circuit != nullptr)) {
                runSimulation();
            }
            ImGui::EndMenu();
        }
        
        ImGui::EndMainMenuBar();
    }
}

void CircuitViewer::renderCircuitGraph() {
    ImGui::Begin("Circuit Graph", &m_show_circuit_window, ImGuiWindowFlags_HorizontalScrollbar);
    
    if (!m_circuit) {
        ImGui::Text("No circuit loaded.");
        ImGui::Text("Use File -> Open Circuit to load a netlist.");
    } else {
        ImGui::Text("Circuit: %s", m_loaded_file.c_str());
        ImGui::Text("Right-click and drag to pan");
        ImGui::Separator();
        
        // Draw circuit using ImGui's draw list
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 canvas_pos = ImGui::GetCursorScreenPos();
        ImVec2 canvas_size = ImGui::GetContentRegionAvail();
        
        if (canvas_size.x < 50.0f) canvas_size.x = 50.0f;
        if (canvas_size.y < 50.0f) canvas_size.y = 50.0f;
        
        // Draw background with grid
        draw_list->AddRectFilled(canvas_pos, 
            ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + canvas_size.y),
            IM_COL32(45, 45, 50, 255));
        
        // Draw grid lines - more visible PSPICE-style grid
        ImU32 minor_grid_color = IM_COL32(55, 55, 60, 120);
        ImU32 major_grid_color = IM_COL32(70, 75, 80, 180);
        
        // Minor grid (25px)
        for (float x = 0; x < canvas_size.x; x += 25.0f) {
            bool is_major = (int(x) % 100 == 0);
            draw_list->AddLine(
                ImVec2(canvas_pos.x + x, canvas_pos.y),
                ImVec2(canvas_pos.x + x, canvas_pos.y + canvas_size.y),
                is_major ? major_grid_color : minor_grid_color,
                is_major ? 1.5f : 1.0f);
        }
        for (float y = 0; y < canvas_size.y; y += 25.0f) {
            bool is_major = (int(y) % 100 == 0);
            draw_list->AddLine(
                ImVec2(canvas_pos.x, canvas_pos.y + y),
                ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + y),
                is_major ? major_grid_color : minor_grid_color,
                is_major ? 1.5f : 1.0f);
        }
        
        // Draw border
        draw_list->AddRect(canvas_pos, 
            ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + canvas_size.y),
            IM_COL32(100, 100, 100, 255));
        
        // Draw wires using pin-to-pin connections (PSPICE style)
        for (const auto& comp : m_circuit->getComponents()) {
            ComponentType type = comp.getType();
            if (type >= ComponentType::AND_GATE && type <= ComponentType::DFF) {
                auto comp_it = m_component_positions.find(comp.getName());
                if (comp_it != m_component_positions.end()) {
                    const ComponentPosition& comp_pos = comp_it->second;
                    
                    // Draw wire for each pin
                    for (const auto& pin : comp_pos.pins) {
                        // Pin position in canvas coordinates
                        ImVec2 pin_pos(canvas_pos.x + comp_pos.x + pin.x_offset,
                                      canvas_pos.y + comp_pos.y + pin.y_offset);
                        
                        // Find the node this pin connects to
                        auto node_it = m_node_positions.find(pin.node_name);
                        if (node_it != m_node_positions.end()) {
                            ImVec2 node_pos(canvas_pos.x + node_it->second.x,
                                          canvas_pos.y + node_it->second.y);
                            
                            // Only draw wire if pin and node are at different positions
                            float dx = std::abs(pin_pos.x - node_pos.x);
                            float dy = std::abs(pin_pos.y - node_pos.y);
                            
                            if (dx > 5.0f || dy > 5.0f) {
                                // Manhattan routing: horizontal then vertical, or vice versa
                                ImVec2 corner;
                                if (pin.is_input) {
                                    // For inputs: route horizontally first to node x, then vertical
                                    corner = ImVec2(node_pos.x, pin_pos.y);
                                } else {
                                    // For outputs: route horizontally to midpoint/node
                                    corner = ImVec2(node_pos.x, pin_pos.y);
                                }
                                
                                // Wire color based on direction
                                ImU32 wire_color = pin.is_input ? 
                                    IM_COL32(100, 200, 255, 255) : IM_COL32(100, 255, 150, 255);
                                ImU32 wire_shadow = IM_COL32(0, 0, 0, 80);
                                
                                // Draw wire segments
                                // Horizontal segment
                                draw_list->AddLine(
                                    ImVec2(pin_pos.x + 1.5f, pin_pos.y + 1.5f),
                                    ImVec2(corner.x + 1.5f, corner.y + 1.5f),
                                    wire_shadow, 2.5f);
                                draw_list->AddLine(pin_pos, corner, wire_color, 2.5f);
                                
                                // Vertical segment (if needed)
                                if (std::abs(corner.y - node_pos.y) > 1.0f) {
                                    draw_list->AddLine(
                                        ImVec2(corner.x + 1.5f, corner.y + 1.5f),
                                        ImVec2(node_pos.x + 1.5f, node_pos.y + 1.5f),
                                        wire_shadow, 2.5f);
                                    draw_list->AddLine(corner, node_pos, wire_color, 2.5f);
                                    
                                    // Junction dot at corner
                                    draw_list->AddCircleFilled(corner, 3.5f, wire_color);
                                }
                            }
                        }
                    }
                }
            }
        }
        
        // Draw components (gates)
        for (const auto& comp : m_circuit->getComponents()) {
            ComponentType type = comp.getType();
            if (type >= ComponentType::AND_GATE && type <= ComponentType::DFF) {
                auto comp_it = m_component_positions.find(comp.getName());
                if (comp_it != m_component_positions.end()) {
                    const ComponentPosition& comp_pos = comp_it->second;
                    ImVec2 gate_center(canvas_pos.x + comp_pos.x, canvas_pos.y + comp_pos.y);
                    
                    // Draw gate symbol
                    std::string texture_name;
                    switch (type) {
                        case ComponentType::AND_GATE: texture_name = "and_gate"; break;
                        case ComponentType::OR_GATE: texture_name = "or_gate"; break;
                        case ComponentType::NOT_GATE: texture_name = "not_gate"; break;
                        case ComponentType::NAND_GATE: texture_name = "nand_gate"; break;
                        case ComponentType::NOR_GATE: texture_name = "nor_gate"; break;
                        case ComponentType::XOR_GATE: texture_name = "xor_gate"; break;
                        case ComponentType::XNOR_GATE: texture_name = "xnor_gate"; break;
                        case ComponentType::DFF: texture_name = "dff"; break;
                        default: break;
                    }
                    
                    float gate_w = 100.0f;  // Increased size for better visibility
                    float gate_h = 100.0f;
                    
                    // Shadow
                    draw_list->AddRectFilled(
                        ImVec2(gate_center.x - gate_w/2 + 3, gate_center.y - gate_h/2 + 3),
                        ImVec2(gate_center.x + gate_w/2 + 3, gate_center.y + gate_h/2 + 3),
                        IM_COL32(0, 0, 0, 80), 5.0f);
                    
                    // Gate texture - render ONLY the texture, no background box
                    if (!texture_name.empty() && m_texture_manager && 
                        m_texture_manager->hasTexture(texture_name)) {
                        unsigned int texID = m_texture_manager->getTexture(texture_name);
                        draw_list->AddImage((ImTextureID)(intptr_t)texID,
                                           ImVec2(gate_center.x - gate_w/2, gate_center.y - gate_h/2),
                                           ImVec2(gate_center.x + gate_w/2, gate_center.y + gate_h/2));
                    } else {
                        // Fallback: draw colored box if texture not found
                        draw_list->AddRectFilled(
                            ImVec2(gate_center.x - gate_w/2, gate_center.y - gate_h/2),
                            ImVec2(gate_center.x + gate_w/2, gate_center.y + gate_h/2),
                            IM_COL32(255, 50, 50, 255), 5.0f);
                        draw_list->AddText(
                            ImVec2(gate_center.x - 30, gate_center.y - 10),
                            IM_COL32(255, 255, 255, 255), "NO TEX");
                    }
                    
                    // Draw visible pins on the component (PSPICE style)
                    for (const auto& pin : comp_pos.pins) {
                        ImVec2 pin_pos(gate_center.x + pin.x_offset,
                                      gate_center.y + pin.y_offset);
                        
                        // Pin appearance
                        ImU32 pin_color = pin.is_input ? 
                            IM_COL32(100, 200, 255, 255) : IM_COL32(100, 255, 150, 255);
                        ImU32 pin_outline = IM_COL32(255, 255, 255, 200);
                        
                        // Draw pin as small circle
                        draw_list->AddCircleFilled(pin_pos, 4.0f, pin_color);
                        draw_list->AddCircle(pin_pos, 4.0f, pin_outline, 0, 1.5f);
                    }
                    
                    // Component label with better styling
                    std::string label = comp.getName();
                    ImVec2 text_size = ImGui::CalcTextSize(label.c_str());
                    ImVec2 text_pos(gate_center.x - text_size.x / 2, gate_center.y + gate_h/2 + 8);
                    
                    // Label background with border
                    draw_list->AddRectFilled(
                        ImVec2(text_pos.x - 5, text_pos.y - 3),
                        ImVec2(text_pos.x + text_size.x + 5, text_pos.y + text_size.y + 3),
                        IM_COL32(35, 40, 50, 240), 3.0f);
                    draw_list->AddRect(
                        ImVec2(text_pos.x - 5, text_pos.y - 3),
                        ImVec2(text_pos.x + text_size.x + 5, text_pos.y + text_size.y + 3),
                        IM_COL32(100, 140, 200, 180), 3.0f, 0, 1.0f);
                    draw_list->AddText(text_pos, IM_COL32(255, 255, 180, 255), label.c_str());
                }
            }
        }
        
        // Draw nodes (signal labels)
        for (const auto& pair : m_node_positions) {
            ImVec2 pos(canvas_pos.x + pair.second.x, canvas_pos.y + pair.second.y);
            
            // Determine node type and color
            ImU32 node_color;
            ImU32 text_color;
            float radius = 6.0f;
            
            if (pair.first == "0" || pair.first == "GND") {
                // Ground nodes
                node_color = IM_COL32(120, 120, 120, 255);
                text_color = IM_COL32(180, 180, 180, 255);
                
                // Draw ground symbol
                draw_list->AddLine(ImVec2(pos.x - 15, pos.y), ImVec2(pos.x + 15, pos.y), 
                                 IM_COL32(150, 150, 150, 255), 3.0f);
                draw_list->AddLine(ImVec2(pos.x - 10, pos.y + 5), ImVec2(pos.x + 10, pos.y + 5), 
                                 IM_COL32(150, 150, 150, 255), 2.0f);
                draw_list->AddLine(ImVec2(pos.x - 5, pos.y + 10), ImVec2(pos.x + 5, pos.y + 10), 
                                 IM_COL32(150, 150, 150, 255), 1.0f);
            } else if (pair.second.x < canvas_pos.x + 50.0f) {
                // Primary input nodes (far left)
                node_color = IM_COL32(100, 255, 120, 255);
                text_color = IM_COL32(180, 255, 180, 255);
                radius = 8.0f;
                
                // Draw input symbol (triangle pointing right) with shadow
                draw_list->AddTriangleFilled(
                    ImVec2(pos.x - 11, pos.y - 9),
                    ImVec2(pos.x - 11, pos.y + 11),
                    ImVec2(pos.x + 9, pos.y + 1),
                    IM_COL32(0, 0, 0, 100));
                draw_list->AddTriangleFilled(
                    ImVec2(pos.x - 14, pos.y - 12),
                    ImVec2(pos.x - 14, pos.y + 12),
                    ImVec2(pos.x + 10, pos.y),
                    node_color);
                draw_list->AddTriangle(
                    ImVec2(pos.x - 14, pos.y - 12),
                    ImVec2(pos.x - 14, pos.y + 12),
                    ImVec2(pos.x + 10, pos.y),
                    IM_COL32(150, 255, 150, 255), 2.0f);
            } else {
                // Internal/output nodes - just show signal name, no large dot
                // Only draw if this is a named signal (not just a connection)
                bool is_named_signal = (pair.first.length() <= 10 && 
                                       pair.first.find("_") == std::string::npos);
                
                if (is_named_signal) {
                    node_color = IM_COL32(255, 220, 100, 255);
                    text_color = IM_COL32(255, 255, 255, 255);
                    radius = 4.0f;
                    
                    // Small connection dot
                    draw_list->AddCircleFilled(pos, radius, node_color);
                    draw_list->AddCircle(pos, radius, IM_COL32(255, 255, 255, 180), 0, 1.5f);
                } else {
                    // Skip drawing for internal auto-generated nodes
                    continue;
                }
            }
            
            // Node label with clean PSPICE styling
            ImVec2 text_size = ImGui::CalcTextSize(pair.first.c_str());
            ImVec2 text_pos(pos.x + 12, pos.y - text_size.y / 2);
            
            // Compact label background
            draw_list->AddRectFilled(
                ImVec2(text_pos.x - 3, text_pos.y - 2),
                ImVec2(text_pos.x + text_size.x + 3, text_pos.y + text_size.y + 2),
                IM_COL32(25, 30, 40, 230), 2.0f);
            
            draw_list->AddText(text_pos, text_color, pair.first.c_str());
        }
    }
    
    ImGui::End();
}

void CircuitViewer::renderComponentsList() {
    ImGui::Begin("Components", &m_show_components_window);
    
    const auto& components = m_circuit->getComponents();
    ImGui::Text("Total Components: %zu", components.size());
    ImGui::Separator();
    
    for (const auto& comp : components) {
        ImGui::Text("%s (%s)", 
            comp.getName().c_str(), 
            Component::typeToString(comp.getType()).c_str());
        ImGui::Indent();
        
        const auto& nodes = comp.getNodes();
        ImGui::Text("Nodes: ");
        ImGui::SameLine();
        for (size_t i = 0; i < nodes.size(); ++i) {
            ImGui::Text("%s", nodes[i].c_str());
            if (i < nodes.size() - 1) {
                ImGui::SameLine();
                ImGui::Text(",");
                ImGui::SameLine();
            }
        }
        
        if (!comp.getValue().empty()) {
            ImGui::Text("Value: %s", comp.getValue().c_str());
        }
        
        ImGui::Unindent();
        ImGui::Separator();
    }
    
    ImGui::End();
}

void CircuitViewer::renderChecksPanel() {
    ImGui::Begin("Design Checks", &m_show_checks_window);
    
    CircuitChecker checker(*m_circuit);
    
    // Run checks
    auto floatingResult = checker.checkFloatingNodes();
    auto isolatedResult = checker.checkIsolatedNodes();
    auto fanoutResult = checker.checkNodeFanout();
    
    // Display results
    ImGui::TextColored(floatingResult.passed ? ImVec4(0,1,0,1) : ImVec4(1,1,0,1),
        "%s", floatingResult.passed ? "[PASS]" : "[WARN]");
    ImGui::SameLine();
    ImGui::Text("Floating Nodes");
    
    ImGui::TextColored(isolatedResult.passed ? ImVec4(0,1,0,1) : ImVec4(1,1,0,1),
        "%s", isolatedResult.passed ? "[PASS]" : "[WARN]");
    ImGui::SameLine();
    ImGui::Text("Isolated Nodes");
    
    ImGui::TextColored(fanoutResult.passed ? ImVec4(0,1,0,1) : ImVec4(1,1,0,1),
        "%s", fanoutResult.passed ? "[PASS]" : "[WARN]");
    ImGui::SameLine();
    ImGui::Text("Node Fanout");
    
    ImGui::Separator();
    
    // Show details
    if (ImGui::CollapsingHeader("Check Details")) {
        for (const auto& detail : floatingResult.details) {
            ImGui::BulletText("%s", detail.c_str());
        }
    }
    
    ImGui::End();
}

void CircuitViewer::calculateNodePositions() {
    m_node_positions.clear();
    m_component_positions.clear();
    
    if (!m_circuit) return;
    
    const auto& nodes = m_circuit->getNodes();
    const auto& components = m_circuit->getComponents();
    
    if (components.empty()) return;
    
    // Grid parameters (like professional EDA tools)
    const float grid_x_spacing = 250.0f;  // Horizontal spacing in pixels
    const float grid_y_spacing = 120.0f;  // Vertical spacing in pixels
    const float left_margin = 120.0f;
    const float top_margin = 80.0f;
    
    // Build connectivity graph
    std::map<std::string, int> component_levels;  // Logic level for each component
    std::map<std::string, std::set<std::string>> component_inputs;  // Input components
    std::set<std::string> ground_nodes;
    std::set<std::string> primary_inputs;
    
    // Identify ground nodes
    for (const auto& node : nodes) {
        if (node == "0" || node == "GND") {
            ground_nodes.insert(node);
        }
    }
    
    // Build component dependency graph
    std::map<std::string, std::string> node_driver;  // Which component drives each node
    
    for (const auto& comp : components) {
        const auto& comp_nodes = comp.getNodes();
        ComponentType type = comp.getType();
        
        // For logic gates, last node is output
        if (type >= ComponentType::AND_GATE && type <= ComponentType::DFF) {
            if (comp_nodes.size() >= 2) {
                std::string output_node = comp_nodes.back();
                node_driver[output_node] = comp.getName();
            }
        }
    }
    
    // Identify primary inputs (nodes with no driver)
    for (const auto& node : nodes) {
        if (ground_nodes.find(node) == ground_nodes.end()) {
            if (node_driver.find(node) == node_driver.end()) {
                primary_inputs.insert(node);
            }
        }
    }
    
    // Calculate logic levels for each component
    for (const auto& comp : components) {
        const auto& comp_nodes = comp.getNodes();
        ComponentType type = comp.getType();
        
        if (type >= ComponentType::AND_GATE && type <= ComponentType::DFF) {
            // Find max level of input components
            int max_input_level = -1;
            
            // Check all input nodes (all except last)
            for (size_t i = 0; i < comp_nodes.size() - 1; ++i) {
                std::string input_node = comp_nodes[i];
                if (node_driver.find(input_node) != node_driver.end()) {
                    std::string input_comp = node_driver[input_node];
                    if (component_levels.find(input_comp) != component_levels.end()) {
                        max_input_level = std::max(max_input_level, component_levels[input_comp]);
                    }
                } else if (primary_inputs.find(input_node) != primary_inputs.end()) {
                    max_input_level = std::max(max_input_level, -1);
                }
            }
            
            component_levels[comp.getName()] = max_input_level + 1;
        }
    }
    
    // Group components by level and assign grid positions
    std::map<int, std::vector<const Component*>> level_components;
    for (const auto& comp : components) {
        ComponentType type = comp.getType();
        if (type >= ComponentType::AND_GATE && type <= ComponentType::DFF) {
            int level = component_levels[comp.getName()];
            level_components[level].push_back(&comp);
        }
    }
    
    // Place components on grid and define their pins
    for (const auto& [level, comps] : level_components) {
        int row = 0;
        for (const Component* comp : comps) {
            ComponentPosition pos;
            pos.grid_col = level;
            pos.grid_row = row;
            pos.x = left_margin + level * grid_x_spacing;
            pos.y = top_margin + row * grid_y_spacing;
            
            // Define pins for this component based on its type and nodes
            const auto& comp_nodes = comp->getNodes();
            ComponentType type = comp->getType();
            
            if (type >= ComponentType::AND_GATE && type <= ComponentType::DFF) {
                // Define input pins on left side
                int num_inputs = comp_nodes.size() - 1;  // Last node is output
                float input_spacing = (num_inputs > 1) ? 40.0f / (num_inputs - 1) : 0;
                
                for (int i = 0; i < num_inputs; i++) {
                    Pin pin;
                    pin.node_name = comp_nodes[i];
                    pin.x_offset = -50.0f;  // Left edge
                    pin.y_offset = (num_inputs == 1) ? 0 : -20.0f + i * input_spacing;
                    pin.is_input = true;
                    pos.pins.push_back(pin);
                }
                
                // Define output pin on right side
                Pin output_pin;
                output_pin.node_name = comp_nodes.back();
                output_pin.x_offset = 50.0f;  // Right edge
                output_pin.y_offset = 0;
                output_pin.is_input = false;
                pos.pins.push_back(output_pin);
            }
            
            m_component_positions[comp->getName()] = pos;
            row++;
        }
    }
    
    // Calculate node positions from component pin positions
    for (const auto& [comp_name, comp_pos] : m_component_positions) {
        for (const auto& pin : comp_pos.pins) {
            // Pin world position
            float pin_x = comp_pos.x + pin.x_offset;
            float pin_y = comp_pos.y + pin.y_offset;
            
            // Set or update node position
            if (m_node_positions.find(pin.node_name) == m_node_positions.end()) {
                NodePosition node_pos;
                node_pos.x = pin_x;
                node_pos.y = pin_y;
                m_node_positions[pin.node_name] = node_pos;
            } else {
                // For outputs, use the pin position
                // For inputs that connect to outputs, average might be needed
                // But for now, if it's an output pin, update the node position
                if (!pin.is_input) {
                    m_node_positions[pin.node_name].x = pin_x;
                    m_node_positions[pin.node_name].y = pin_y;
                }
            }
        }
    }
    
    // Place primary input nodes
    int input_row = 0;
    for (const auto& input : primary_inputs) {
        if (m_node_positions.find(input) == m_node_positions.end()) {
            NodePosition pos;
            pos.x = left_margin - 100.0f;
            pos.y = top_margin + input_row * grid_y_spacing;
            m_node_positions[input] = pos;
            input_row++;
        }
    }
    
    // Place ground nodes
    int ground_col = 0;
    for (const auto& node : ground_nodes) {
        NodePosition pos;
        pos.x = left_margin + ground_col * 100.0f;
        pos.y = top_margin + 500.0f;  // Bottom
        m_node_positions[node] = pos;
        ground_col++;
    }
}

void CircuitViewer::openFileDialog() {
    m_show_file_dialog = true;
}

void CircuitViewer::renderFileDialog() {
    // Open popup when flag is set
    if (m_show_file_dialog) {
        ImGui::OpenPopup("Load Circuit");
        m_show_file_dialog = false;
    }
    
    // Render popup modal
    if (ImGui::BeginPopupModal("Load Circuit", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Select a circuit to load:");
        ImGui::Separator();
        
        ImGui::Text("Analog Circuits:");
        if (ImGui::Button("Simple Circuit")) {
            loadCircuit("../../examples/simple_circuit.sp");
            ImGui::CloseCurrentPopup();
        }
        
        if (ImGui::Button("Test Circuit")) {
            loadCircuit("../../examples/test_circuit.sp");
            ImGui::CloseCurrentPopup();
        }
        
        ImGui::Separator();
        ImGui::Text("Digital Circuits:");
        
        ImGui::Text("Combinational:");
        if (ImGui::Button("AND Gate")) {
            loadCircuit("../../examples/digital_and.sp");
            ImGui::CloseCurrentPopup();
        }
        
        if (ImGui::Button("Half Adder")) {
            loadCircuit("../../examples/half_adder.sp");
            ImGui::CloseCurrentPopup();
        }
        
        if (ImGui::Button("Full Adder")) {
            loadCircuit("../../examples/full_adder.sp");
            ImGui::CloseCurrentPopup();
        }
        
        if (ImGui::Button("2-to-1 Multiplexer")) {
            loadCircuit("../../examples/mux_2to1.sp");
            ImGui::CloseCurrentPopup();
        }
        
        if (ImGui::Button("4-to-1 Multiplexer")) {
            loadCircuit("../../examples/mux_4to1.sp");
            ImGui::CloseCurrentPopup();
        }
        
        if (ImGui::Button("2-to-4 Decoder")) {
            loadCircuit("../../examples/decoder_2to4.sp");
            ImGui::CloseCurrentPopup();
        }
        
        ImGui::Separator();
        ImGui::Text("Sequential:");
        if (ImGui::Button("SR Latch")) {
            loadCircuit("../../examples/sr_latch.sp");
            ImGui::CloseCurrentPopup();
        }
        
        if (ImGui::Button("D Latch")) {
            loadCircuit("../../examples/d_latch.sp");
            ImGui::CloseCurrentPopup();
        }
        
        if (ImGui::Button("4-bit Counter")) {
            loadCircuit("../../examples/counter_4bit.sp");
            ImGui::CloseCurrentPopup();
        }
        
        ImGui::Separator();
        if (ImGui::Button("Cancel")) {
            ImGui::CloseCurrentPopup();
        }
        
        ImGui::EndPopup();
    }
}

ImVec2 CircuitViewer::lerp(ImVec2 a, ImVec2 b, float t) {
    return ImVec2(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t);
}

void CircuitViewer::drawWire(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2) {
    draw_list->AddLine(p1, p2, IM_COL32(200, 200, 200, 255), 2.0f);
}

void CircuitViewer::drawResistor(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label) {
    ImVec2 mid = lerp(p1, p2, 0.5f);
    
    // Draw wires
    draw_list->AddLine(p1, mid, IM_COL32(200, 200, 200, 255), 2.0f);
    draw_list->AddLine(mid, p2, IM_COL32(200, 200, 200, 255), 2.0f);
    
    if (m_texture_manager && m_texture_manager->hasTexture("resistor")) {
        unsigned int texID = m_texture_manager->getTexture("resistor");
        int w, h;
        m_texture_manager->getTextureDimensions("resistor", w, h);
        
        // Calculate rotation
        ImVec2 dir = ImVec2(p2.x - p1.x, p2.y - p1.y);
        float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
        dir.x /= len; dir.y /= len;
        ImVec2 perp(-dir.y, dir.x);
        
        // Draw rotated image
        float size = 40.0f;
        ImVec2 corners[4] = {
            ImVec2(mid.x - dir.x * size - perp.x * size * 0.3f, mid.y - dir.y * size - perp.y * size * 0.3f),
            ImVec2(mid.x + dir.x * size - perp.x * size * 0.3f, mid.y + dir.y * size - perp.y * size * 0.3f),
            ImVec2(mid.x + dir.x * size + perp.x * size * 0.3f, mid.y + dir.y * size + perp.y * size * 0.3f),
            ImVec2(mid.x - dir.x * size + perp.x * size * 0.3f, mid.y - dir.y * size + perp.y * size * 0.3f)
        };
        
        ImVec2 uvs[4] = {{0,0}, {1,0}, {1,1}, {0,1}};
        draw_list->AddImageQuad((ImTextureID)(intptr_t)texID, 
                               corners[0], corners[1], corners[2], corners[3],
                               uvs[0], uvs[1], uvs[2], uvs[3]);
    }
    
    // Label
    ImVec2 perp(-p2.y + p1.y, p2.x - p1.x);
    float plen = sqrtf(perp.x * perp.x + perp.y * perp.y);
    perp.x = perp.x / plen * 25;
    perp.y = perp.y / plen * 25;
    
    ImVec2 label_pos(mid.x + perp.x, mid.y + perp.y);
    ImVec2 text_size = ImGui::CalcTextSize(label.c_str());
    ImVec2 text_pos(label_pos.x - text_size.x / 2, label_pos.y - text_size.y / 2);
    
    draw_list->AddRectFilled(
        ImVec2(text_pos.x - 3, text_pos.y - 2),
        ImVec2(text_pos.x + text_size.x + 3, text_pos.y + text_size.y + 2),
        IM_COL32(0, 0, 0, 200), 3.0f);
    draw_list->AddText(text_pos, IM_COL32(255, 220, 100, 255), label.c_str());
}

void CircuitViewer::drawCapacitor(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label) {
    ImVec2 mid = lerp(p1, p2, 0.5f);
    
    draw_list->AddLine(p1, mid, IM_COL32(200, 200, 200, 255), 2.0f);
    draw_list->AddLine(mid, p2, IM_COL32(200, 200, 200, 255), 2.0f);
    
    if (m_texture_manager && m_texture_manager->hasTexture("capacitor")) {
        unsigned int texID = m_texture_manager->getTexture("capacitor");
        
        ImVec2 dir = ImVec2(p2.x - p1.x, p2.y - p1.y);
        float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
        dir.x /= len; dir.y /= len;
        ImVec2 perp(-dir.y, dir.x);
        
        float size = 35.0f;
        ImVec2 corners[4] = {
            ImVec2(mid.x - dir.x * size - perp.x * size * 0.4f, mid.y - dir.y * size - perp.y * size * 0.4f),
            ImVec2(mid.x + dir.x * size - perp.x * size * 0.4f, mid.y + dir.y * size - perp.y * size * 0.4f),
            ImVec2(mid.x + dir.x * size + perp.x * size * 0.4f, mid.y + dir.y * size + perp.y * size * 0.4f),
            ImVec2(mid.x - dir.x * size + perp.x * size * 0.4f, mid.y - dir.y * size + perp.y * size * 0.4f)
        };
        
        ImVec2 uvs[4] = {{0,0}, {1,0}, {1,1}, {0,1}};
        draw_list->AddImageQuad((ImTextureID)(intptr_t)texID,
                               corners[0], corners[1], corners[2], corners[3],
                               uvs[0], uvs[1], uvs[2], uvs[3]);
    }
    
    // Label
    ImVec2 perp(-p2.y + p1.y, p2.x - p1.x);
    float plen = sqrtf(perp.x * perp.x + perp.y * perp.y);
    perp.x = perp.x / plen * 28;
    perp.y = perp.y / plen * 28;
    
    ImVec2 label_pos(mid.x + perp.x, mid.y + perp.y);
    ImVec2 text_size = ImGui::CalcTextSize(label.c_str());
    ImVec2 text_pos(label_pos.x - text_size.x / 2, label_pos.y - text_size.y / 2);
    
    draw_list->AddRectFilled(
        ImVec2(text_pos.x - 3, text_pos.y - 2),
        ImVec2(text_pos.x + text_size.x + 3, text_pos.y + text_size.y + 2),
        IM_COL32(0, 0, 0, 200), 3.0f);
    draw_list->AddText(text_pos, IM_COL32(100, 200, 255, 255), label.c_str());
}

void CircuitViewer::drawInductor(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label) {
    ImVec2 mid = lerp(p1, p2, 0.5f);
    
    draw_list->AddLine(p1, mid, IM_COL32(200, 200, 200, 255), 2.0f);
    draw_list->AddLine(mid, p2, IM_COL32(200, 200, 200, 255), 2.0f);
    
    if (m_texture_manager && m_texture_manager->hasTexture("inductor")) {
        unsigned int texID = m_texture_manager->getTexture("inductor");
        
        ImVec2 dir = ImVec2(p2.x - p1.x, p2.y - p1.y);
        float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
        dir.x /= len; dir.y /= len;
        ImVec2 perp(-dir.y, dir.x);
        
        float size = 45.0f;
        ImVec2 corners[4] = {
            ImVec2(mid.x - dir.x * size - perp.x * size * 0.25f, mid.y - dir.y * size - perp.y * size * 0.25f),
            ImVec2(mid.x + dir.x * size - perp.x * size * 0.25f, mid.y + dir.y * size - perp.y * size * 0.25f),
            ImVec2(mid.x + dir.x * size + perp.x * size * 0.25f, mid.y + dir.y * size + perp.y * size * 0.25f),
            ImVec2(mid.x - dir.x * size + perp.x * size * 0.25f, mid.y - dir.y * size + perp.y * size * 0.25f)
        };
        
        ImVec2 uvs[4] = {{0,0}, {1,0}, {1,1}, {0,1}};
        draw_list->AddImageQuad((ImTextureID)(intptr_t)texID,
                               corners[0], corners[1], corners[2], corners[3],
                               uvs[0], uvs[1], uvs[2], uvs[3]);
    }
    
    // Label
    ImVec2 perp(-p2.y + p1.y, p2.x - p1.x);
    float plen = sqrtf(perp.x * perp.x + perp.y * perp.y);
    perp.x = perp.x / plen * 30;
    perp.y = perp.y / plen * 30;
    
    ImVec2 label_pos(mid.x + perp.x, mid.y + perp.y);
    ImVec2 text_size = ImGui::CalcTextSize(label.c_str());
    ImVec2 text_pos(label_pos.x - text_size.x / 2, label_pos.y - text_size.y / 2);
    
    draw_list->AddRectFilled(
        ImVec2(text_pos.x - 3, text_pos.y - 2),
        ImVec2(text_pos.x + text_size.x + 3, text_pos.y + text_size.y + 2),
        IM_COL32(0, 0, 0, 200), 3.0f);
    draw_list->AddText(text_pos, IM_COL32(255, 180, 100, 255), label.c_str());
}

void CircuitViewer::drawVoltageSource(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label) {
    ImVec2 mid = lerp(p1, p2, 0.5f);
    
    draw_list->AddLine(p1, mid, IM_COL32(200, 200, 200, 255), 2.0f);
    draw_list->AddLine(mid, p2, IM_COL32(200, 200, 200, 255), 2.0f);
    
    if (m_texture_manager && m_texture_manager->hasTexture("vsource")) {
        unsigned int texID = m_texture_manager->getTexture("vsource");
        
        float size = 25.0f;
        draw_list->AddImage((ImTextureID)(intptr_t)texID,
                           ImVec2(mid.x - size, mid.y - size),
                           ImVec2(mid.x + size, mid.y + size));
    }
    
    // Label
    ImVec2 perp(-p2.y + p1.y, p2.x - p1.x);
    float plen = sqrtf(perp.x * perp.x + perp.y * perp.y);
    perp.x = perp.x / plen * 35;
    perp.y = perp.y / plen * 35;
    
    ImVec2 label_pos(mid.x + perp.x, mid.y + perp.y);
    ImVec2 text_size = ImGui::CalcTextSize(label.c_str());
    ImVec2 text_pos(label_pos.x - text_size.x / 2, label_pos.y - text_size.y / 2);
    
    draw_list->AddRectFilled(
        ImVec2(text_pos.x - 3, text_pos.y - 2),
        ImVec2(text_pos.x + text_size.x + 3, text_pos.y + text_size.y + 2),
        IM_COL32(0, 0, 0, 200), 3.0f);
    draw_list->AddText(text_pos, IM_COL32(255, 150, 150, 255), label.c_str());
}

void CircuitViewer::drawLogicGate(ImDrawList* draw_list, ImVec2 p1, ImVec2 p2, const std::string& label, ComponentType type) {
    // Calculate gate position in the middle of the wire path
    ImVec2 mid = lerp(p1, p2, 0.5f);
    
    // Get texture name based on gate type
    std::string texture_name;
    switch (type) {
        case ComponentType::AND_GATE: texture_name = "and_gate"; break;
        case ComponentType::OR_GATE: texture_name = "or_gate"; break;
        case ComponentType::NOT_GATE: texture_name = "not_gate"; break;
        case ComponentType::NAND_GATE: texture_name = "nand_gate"; break;
        case ComponentType::NOR_GATE: texture_name = "nor_gate"; break;
        case ComponentType::XOR_GATE: texture_name = "xor_gate"; break;
        case ComponentType::DFF: texture_name = "dff"; break;
        default: texture_name = ""; break;
    }
    
    // Gate size
    float gate_width = 60.0f;
    float gate_height = 45.0f;
    
    // Draw orthogonal wires (like professional EDA tools)
    // Input wire: horizontal from p1 to gate left side
    ImVec2 gate_left(mid.x - gate_width / 2, mid.y);
    ImVec2 gate_right(mid.x + gate_width / 2, mid.y);
    
    // Draw input wire with right-angle routing
    if (p1.x < mid.x - gate_width / 2) {
        // Horizontal then vertical approach
        ImVec2 corner(mid.x - gate_width / 2 - 10, p1.y);
        draw_list->AddLine(p1, corner, IM_COL32(100, 200, 255, 255), 2.5f);
        draw_list->AddLine(corner, ImVec2(corner.x, mid.y), IM_COL32(100, 200, 255, 255), 2.5f);
        draw_list->AddLine(ImVec2(corner.x, mid.y), gate_left, IM_COL32(100, 200, 255, 255), 2.5f);
    } else {
        draw_list->AddLine(p1, gate_left, IM_COL32(100, 200, 255, 255), 2.5f);
    }
    
    // Draw output wire with right-angle routing
    if (p2.x > mid.x + gate_width / 2) {
        ImVec2 corner(mid.x + gate_width / 2 + 10, p2.y);
        draw_list->AddLine(gate_right, ImVec2(corner.x, mid.y), IM_COL32(100, 255, 100, 255), 2.5f);
        draw_list->AddLine(ImVec2(corner.x, mid.y), corner, IM_COL32(100, 255, 100, 255), 2.5f);
        draw_list->AddLine(corner, p2, IM_COL32(100, 255, 100, 255), 2.5f);
    } else {
        draw_list->AddLine(gate_right, p2, IM_COL32(100, 255, 100, 255), 2.5f);
    }
    
    // Draw the gate symbol box
    if (!texture_name.empty() && m_texture_manager && m_texture_manager->hasTexture(texture_name)) {
        unsigned int texID = m_texture_manager->getTexture(texture_name);
        
        // Background box for gate
        draw_list->AddRectFilled(
            ImVec2(mid.x - gate_width / 2 - 3, mid.y - gate_height / 2 - 3),
            ImVec2(mid.x + gate_width / 2 + 3, mid.y + gate_height / 2 + 3),
            IM_COL32(40, 45, 55, 255), 3.0f);
        
        // Border
        draw_list->AddRect(
            ImVec2(mid.x - gate_width / 2 - 3, mid.y - gate_height / 2 - 3),
            ImVec2(mid.x + gate_width / 2 + 3, mid.y + gate_height / 2 + 3),
            IM_COL32(100, 150, 200, 255), 3.0f, 0, 2.0f);
        
        // Gate texture
        draw_list->AddImage((ImTextureID)(intptr_t)texID,
                           ImVec2(mid.x - gate_width / 2, mid.y - gate_height / 2),
                           ImVec2(mid.x + gate_width / 2, mid.y + gate_height / 2));
    } else {
        // Fallback box if texture not available
        draw_list->AddRectFilled(
            ImVec2(mid.x - gate_width / 2, mid.y - gate_height / 2),
            ImVec2(mid.x + gate_width / 2, mid.y + gate_height / 2),
            IM_COL32(60, 60, 80, 255), 3.0f);
    }
    
    // Draw component label below the gate
    ImVec2 text_size = ImGui::CalcTextSize(label.c_str());
    ImVec2 text_pos(mid.x - text_size.x / 2, mid.y + gate_height / 2 + 8);
    
    // Label background
    draw_list->AddRectFilled(
        ImVec2(text_pos.x - 4, text_pos.y - 2),
        ImVec2(text_pos.x + text_size.x + 4, text_pos.y + text_size.y + 2),
        IM_COL32(0, 0, 0, 200), 3.0f);
    
    // Label text
    draw_list->AddText(text_pos, IM_COL32(255, 255, 100, 255), label.c_str());
}

void CircuitViewer::runSimulation() {
    if (!m_circuit) return;
    
    // Always recreate simulator to ensure fresh state
    if (m_simulator) {
        delete m_simulator;
    }
    m_simulator = new LogicSimulator(*m_circuit);
    
    // Set up input patterns with square waves at different frequencies
    std::map<std::string, std::vector<bool>> input_patterns;
    
    // Auto-detect input nodes: nodes driven by VSOURCE or PULSE
    const auto& nodes = m_circuit->getNodes();
    std::vector<std::string> detected_inputs;
    
    std::cout << "\n=== Input Detection ===" << std::endl;
    for (const auto& node : nodes) {
        if (node == "0" || node == "GND") continue;
        
        const auto& components_at_node = m_circuit->getComponentsAtNode(node);
        
        // Check if this node is driven by a voltage source (input)
        for (const Component& comp : components_at_node) {
            if (comp.getType() == ComponentType::VOLTAGE_SOURCE) {
                // Check if node is the positive terminal (output of voltage source)
                if (comp.getNodes().size() >= 1 && comp.getNodes()[0] == node) {
                    detected_inputs.push_back(node);
                    std::cout << "Detected input: " << node << " (driven by " << comp.getName() << ")" << std::endl;
                    break;
                }
            }
        }
    }
    
    std::cout << "Total inputs detected: " << detected_inputs.size() << std::endl;
    
    // Generate square wave patterns with different frequencies for each input
    for (size_t input_idx = 0; input_idx < detected_inputs.size(); ++input_idx) {
        const std::string& node = detected_inputs[input_idx];
        std::vector<bool> pattern;
        
        // Create square waves with period doubling for each input
        // Input 0 (e.g., A): period=2 -> 01010101
        // Input 1 (e.g., B): period=4 -> 00110011
        // Input 2 (e.g., C): period=8 -> 00001111
        int period = 2 << input_idx;  // 2, 4, 8, 16, ...
        
        for (int i = 0; i < 8; ++i) {
            pattern.push_back(((i / (period / 2)) & 1) != 0);
        }
        input_patterns[node] = pattern;
        
        // Debug output
        std::cout << "Input[" << input_idx << "] " << node << " (period=" << period << "): ";
        for (bool b : pattern) std::cout << (b ? "1" : "0");
        std::cout << std::endl;
    }
    
    // Run simulation
    for (const auto& [node, pattern] : input_patterns) {
        std::vector<int> int_pattern;
        for (bool val : pattern) {
            int_pattern.push_back(val ? 1 : 0);
        }
        m_simulator->setInputPattern(node, int_pattern);
    }
    m_simulator->simulate(8);  // 8 time steps
    
    // Show waveform window
    m_show_waveform_window = true;
    
    std::cout << "Simulation completed!" << std::endl;
}

void CircuitViewer::renderWaveformViewer() {
    ImGui::Begin("Waveform Viewer", &m_show_waveform_window);
    
    if (!m_simulator) {
        ImGui::Text("No simulation data available.");
        ImGui::Text("Run simulation first.");
        ImGui::End();
        return;
    }
    
    const auto& waveforms = m_simulator->getWaveforms();
    
    if (waveforms.empty()) {
        ImGui::Text("No waveform data to display.");
        ImGui::End();
        return;
    }
    
    ImGui::Text("Signal Waveforms:");
    ImGui::Separator();
    
    // Waveform rendering parameters
    const float waveform_height = 60.0f;
    const float waveform_width = 400.0f;
    const float time_scale = waveform_width / 8.0f;  // 8 timesteps
    
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    
    // Display waveforms (skip GND and constant-zero signals)
    for (const auto& waveform : waveforms) {
        // Skip ground nodes and signals that look like internal nodes
        if (waveform.name == "0" || waveform.name == "GND" || waveform.name == "1)") {
            continue;
        }
        
        // Skip signals that are always 0 (check if all values are 0)
        bool all_zero = true;
        for (int val : waveform.values) {
            if (val != 0) {
                all_zero = false;
                break;
            }
        }
        if (all_zero && waveform.name.find("PULSE") != std::string::npos) {
            continue;  // Skip PULSE nodes that are always 0
        }
        
        ImGui::Text("%s", waveform.name.c_str());
        
        ImVec2 canvas_pos = ImGui::GetCursorScreenPos();
        ImVec2 canvas_size(waveform_width, waveform_height);
        
        // Background
        draw_list->AddRectFilled(canvas_pos, 
            ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + canvas_size.y),
            IM_COL32(30, 35, 45, 255));
        
        // Grid lines (time divisions)
        for (int t = 0; t <= 8; ++t) {
            float x = canvas_pos.x + t * time_scale;
            draw_list->AddLine(ImVec2(x, canvas_pos.y), 
                ImVec2(x, canvas_pos.y + canvas_size.y),
                IM_COL32(50, 55, 65, 255), 1.0f);
        }
        
        // Reference lines for logic 0 and logic 1
        float y_low = canvas_pos.y + canvas_size.y - 10;
        float y_high = canvas_pos.y + 10;
        
        draw_list->AddLine(ImVec2(canvas_pos.x, y_low), 
            ImVec2(canvas_pos.x + canvas_size.x, y_low),
            IM_COL32(80, 80, 90, 180), 1.0f);
        draw_list->AddLine(ImVec2(canvas_pos.x, y_high), 
            ImVec2(canvas_pos.x + canvas_size.x, y_high),
            IM_COL32(80, 80, 90, 180), 1.0f);
        
        // Draw digital waveform as proper square wave
        if (!waveform.values.empty()) {
            ImU32 wave_color = IM_COL32(100, 200, 255, 255);
            
            for (size_t i = 0; i < waveform.values.size(); ++i) {
                float x1 = canvas_pos.x + i * time_scale;
                float x2 = canvas_pos.x + (i + 1) * time_scale;
                float y = waveform.values[i] ? y_high : y_low;
                
                // Horizontal line for this timestep
                draw_list->AddLine(ImVec2(x1, y), ImVec2(x2, y), wave_color, 2.0f);
                
                // Vertical transition to next value
                if (i + 1 < waveform.values.size()) {
                    float y_next = waveform.values[i + 1] ? y_high : y_low;
                    if (y != y_next) {
                        draw_list->AddLine(ImVec2(x2, y), ImVec2(x2, y_next), wave_color, 2.0f);
                    }
                }
            }
        }
        
        // Reserve space for the canvas
        ImGui::Dummy(canvas_size);
        ImGui::Spacing();
    }
    
    ImGui::End();
}
