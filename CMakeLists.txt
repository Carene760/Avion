cmake_minimum_required(VERSION 3.16)
project(AvionGame)

set(CMAKE_CXX_STANDARD 17)

# --- ImGui sources ---
file(GLOB IMGUI_SOURCES imgui/*.cpp)

# --- All project source files ---
add_executable(AvionGame
    src/main.cpp

    # Model
    src/model/Avion.cpp

    # Repository
    src/repository/AvionRepository.cpp
    src/repository/PisteRepository.cpp

    # Controller
    src/controller/AvionController.cpp

    # View — SFML rendering
    src/view/object/AvionRender.cpp

    # View — ImGui pages
    src/view/page/VolPage.cpp
    src/view/page/TimerPage.cpp

    # ImGui (bundled)
    ${IMGUI_SOURCES}
)

# --- Include directories ---
target_include_directories(AvionGame PRIVATE
    include/         # our headers (model/, controller/, view/)
    imgui/           # ImGui headers
)

# --- Find and link SFML 3 ---
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)
target_link_libraries(AvionGame PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

# --- Find and link OpenGL (required by ImGui-SFML) ---
find_package(OpenGL REQUIRED)
target_link_libraries(AvionGame PRIVATE OpenGL::GL)