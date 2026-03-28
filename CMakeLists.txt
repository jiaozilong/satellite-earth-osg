cmake_minimum_required(VERSION 3.10)
project(SatelliteEarthViewer VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenSceneGraph using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(OPENSCENEGRAPH REQUIRED openscenegraph)

# Add executable
add_executable(satellite_viewer main.cpp)

# Include directories
target_include_directories(satellite_viewer PRIVATE ${OPENSCENEGRAPH_INCLUDE_DIRS})

# Link OpenSceneGraph libraries
target_link_libraries(satellite_viewer ${OPENSCENEGRAPH_LIBRARIES})

# Install target
install(TARGETS satellite_viewer DESTINATION bin)