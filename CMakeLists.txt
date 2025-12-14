cmake_minimum_required(VERSION 3.10)

# vcpkg toolchain (must be set BEFORE project())
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "C:/Work/Vibe_Coding/vcpkg/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "Vcpkg toolchain file")
endif()

project(EDATool VERSION 0.1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(imgui CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(GLEW REQUIRED)
find_package(OpenGL REQUIRED)

# Include directories
include_directories(include)

# Console version (existing)
add_executable(edatool 
    src/main.cpp
    src/NetlistReader.cpp
    src/Component.cpp
    src/NetlistParser.cpp
    src/Circuit.cpp
    src/CircuitChecker.cpp
    src/PathFinder.cpp
    src/ReportGenerator.cpp
)

# GUI version (new)
add_executable(edatool-gui
    src/gui_main.cpp
    src/NetlistReader.cpp
    src/Component.cpp
    src/NetlistParser.cpp
    src/Circuit.cpp
    src/CircuitChecker.cpp
    src/PathFinder.cpp
    src/CircuitViewer.cpp
    src/TextureManager.cpp
    src/LogicSimulator.cpp
)

# Link libraries for GUI
target_link_libraries(edatool-gui PRIVATE 
    imgui::imgui
    glfw
    GLEW::GLEW
    OpenGL::GL
)

# Enable warnings
if(MSVC)
    target_compile_options(edatool PRIVATE /W4)
    target_compile_options(edatool-gui PRIVATE /W4)
else()
    target_compile_options(edatool PRIVATE -Wall -Wextra -pedantic)
    target_compile_options(edatool-gui PRIVATE -Wall -Wextra -pedantic)
endif()