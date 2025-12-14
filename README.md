# EDA Tool - Electronic Design Automation Tool

A C++ educational project for learning circuit analysis and digital logic simulation with a professional PSPICE-style graphical interface.

## Features

### Circuit Analysis
- **Netlist Parsing**: Reads SPICE-like netlist format
- **Circuit Graph**: Builds graph representation with nodes and components
- **Design Rule Checks**: Detects floating nodes, isolated nodes, and high fanout
- **Path Finding**: DFS and BFS algorithms for connectivity analysis
- **Report Generation**: Generates analysis reports to files

### Professional GUI Interface
- **PSPICE-Style Rendering**: Professional schematic view with visible pins
- **Grid-Based Layout**: 25px minor grid, 100px major grid for precise component placement
- **Pin-to-Pin Wiring**: Manhattan routing with clean orthogonal paths
- **Image-Based Components**: High-quality 200×200 PNG symbols for all components
- **Component List**: Detailed view of all circuit elements
- **Design Checks Panel**: Real-time design rule checking results
- **Interactive Waveform Viewer**: Digital signal visualization with proper square waves

### Circuit Rendering Features
- **Visible Connection Pins**: 4px circles marking all input/output pins
- **Color-Coded Wires**: Blue for inputs, green for outputs
- **Junction Dots**: Visual markers at wire corners and intersections
- **Wire Shadows**: Enhanced depth perception
- **Clean Labels**: Signal names with compact styling

### Analog Components
- Resistor (R)
- Capacitor (C)
- Inductor (L)
- Voltage Source (V)

### Digital Logic Components
- AND Gate
- OR Gate
- NOT Gate (Inverter)
- NAND Gate
- NOR Gate
- XOR Gate
- XNOR Gate
- D Flip-Flop (DFF)

### Logic Simulation
- **Digital Circuit Simulation**: Simulates logic gate behavior
- **Waveform Viewer**: Displays signal waveforms over time (like Synopsis VCS)
- **Input Pattern Generation**: Auto-detects inputs and generates test patterns
- **Multi-timestep Simulation**: Simulates circuit behavior over multiple clock cycles

## Building the Project

### Prerequisites
- CMake 3.10 or higher
- C++17 compatible compiler (MSVC, GCC, or Clang)
- vcpkg for package management
- Python 3.x with PIL/Pillow (for generating component symbols)

### vcpkg Dependencies
```bash
vcpkg install imgui[glfw-binding,opengl3-binding]
vcpkg install glfw3
vcpkg install glew
vcpkg install opengl
```

### Build Steps
```bash
mkdir build
cd build
cmake -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake ..
cmake --build . --config Debug
```

### Generate Component Symbols
```bash
python generate_symbols.py      # Generate analog component images
python generate_logic_gates.py  # Generate logic gate images
```

### Copy Assets to Build Directory
```bash
# Windows PowerShell
Copy-Item -Path "assets\symbols\*.png" -Destination "build\Debug\assets\symbols\" -Force
```

## Usage

### Console Version
```bash
.\build\Debug\edatool.exe
```

### GUI Version
```bash
.\build\Debug\edatool-gui.exe
```

### GUI Operations
1. **Load Circuit**: File → Open Circuit... (or click File menu)
2. **View Options**: 
   - Circuit Graph: Visual circuit display
   - Components: List of all components
   - Checks: Design rule check results
   - Waveform Viewer: Signal waveforms (after simulation)
3. **Run Simulation**: Simulation → Run Logic Simulation
4. **View Waveforms**: The waveform window automatically opens after simulation

## Netlist Format

### Analog Circuit Example
```spice
* Simple RC Circuit
R1 N1 N2 1k
C1 N2 0 10u
V1 N1 0 5V
.end
```

### Digital Circuit Example
```spice
* AND Gate Example
U1 A B Y AND
.end
```

### Half Adder Example
```spice
* Half Adder Circuit
U1 A B SUM XOR
U2 A B CARRY AND
.end
```

### Full Adder Example
```spice
* Full Adder Circuit
X1 A B S1 XOR
X2 CIN S1 SUM XOR
X3 A B C1 AND
X4 CIN S1 C2 AND
X5 C1 C2 COUT OR
.end
```

## Component Naming Convention
- **R**: Resistor (e.g., R1, R2)
- **C**: Capacitor (e.g., C1, C2)
- **L**: Inductor (e.g., L1, L2)
- **V**: Voltage Source (e.g., V1, V2)
- **U** or **X**: Logic Gates (e.g., U1, X1)

## Logic Gate Format
Format: `<name> <input1> <input2> <output> <type>`
- Types: AND, OR, NOT, NAND, NOR, XOR, XNOR, DFF
- NOT gate uses only 2 nodes: `U1 A Y NOT`
- Other gates use 3+ nodes: `U1 A B Y AND`

## Example Circuits

### Analog Circuits
- `examples/simple_circuit.sp`: Basic resistor circuit
- `examples/rc_filter.sp`: RC low-pass filter
- `examples/bridge_circuit.sp`: Resistor bridge
- `examples/lc_tank.sp`: LC resonant circuit
- `examples/amplifier.sp`: Multi-stage amplifier
- `examples/complex_network.sp`: Complex resistor network

### Digital Circuits
- `examples/digital_and.sp`: Simple AND gate
- `examples/half_adder.sp`: Half adder (XOR + AND)
- `examples/full_adder.sp`: Full adder (5 gates)
- `examples/mux_2to1.sp`: 2-to-1 Multiplexer
- `examples/mux_4to1.sp`: 4-to-1 Multiplexer
- `examples/decoder_2to4.sp`: 2-to-4 Decoder
- `examples/sr_latch.sp`: SR Latch (sequential)
- `examples/d_latch.sp`: D Latch (sequential)
- `examples/counter_4bit.sp`: 4-bit Counter (sequential)

## PSPICE-Style Design Details

### Pin-Based Rendering System
- Each component has defined connection pins with precise offsets
- Pins are visible as 4px colored circles:
  - **Blue**: Input pins
  - **Green**: Output pins
- Standard pin positions for 100×100 gate size:
  - Left edge (inputs): x = -50, y spacing based on input count
  - Right edge (output): x = +50, y = 0

### Manhattan Wire Routing
- Wires route from pin to pin using orthogonal segments
- Algorithm: horizontal-then-vertical or vertical-then-horizontal
- Connection dots mark wire corners
- Color-coded based on signal type

### Grid System
- Minor grid: 25px spacing (light gray)
- Major grid: 100px spacing (darker gray, thicker lines)
- Components align to grid for professional appearance

## Architecture

### Core Classes
- **Component**: Represents circuit elements (resistors, gates, etc.)
- **Circuit**: Graph-based circuit representation
- **CircuitChecker**: Design rule checking algorithms
- **PathFinder**: Graph traversal algorithms (DFS, BFS)
- **NetlistParser**: Parses SPICE-like netlist files
- **NetlistReader**: File I/O operations
- **ReportGenerator**: Creates analysis reports

### GUI Classes
- **CircuitViewer**: Main GUI application (ImGui)
- **TextureManager**: Loads and manages OpenGL textures
- **LogicSimulator**: Digital logic simulation engine

### Data Structures
- Adjacency lists for circuit graph
- Component type enumeration
- Signal waveform storage

## Technology Stack
- **Language**: C++17
- **Build System**: CMake
- **GUI Framework**: Dear ImGui with GLFW and OpenGL 3.3
- **Graphics**: OpenGL, GLEW, stb_image
- **Image Generation**: Python with PIL/Pillow

## Learning Objectives
This project teaches:
1. C++ fundamentals (classes, STL, memory management)
2. Data structures (graphs, adjacency lists)
3. Graph algorithms (DFS, BFS, connectivity)
4. CMake build system
5. GUI programming with ImGui
6. OpenGL texture rendering
7. Digital logic simulation
8. Circuit analysis algorithms

## Future Enhancements
- [ ] More logic components (multiplexers, decoders, etc.)
- [ ] Sequential circuit simulation with clock
- [ ] Save/export waveforms
- [ ] Custom input pattern editor
- [ ] Schematic auto-layout algorithms
- [ ] SPICE-accurate analog simulation
- [ ] Multi-format file import/export
- [ ] Timing analysis
- [ ] Critical path detection

## License
Educational project - free to use and modify.

## Author
Created as a learning project for C++ and EDA tools development.
