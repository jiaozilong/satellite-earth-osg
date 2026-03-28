cmake_minimum_required(VERSION 3.10)
project(SatelliteEarthViewer VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenSceneGraph
find_package(OpenSceneGraph REQUIRED)
find_package(osgDB REQUIRED)
find_package(osgViewer REQUIRED)
find_package(osgProducer REQUIRED)

# Add executable
add_executable(satellite_viewer main.cpp)

# Link OpenSceneGraph libraries
target_link_libraries(satellite_viewer 
    OpenSceneGraph::osg
    OpenSceneGraph::osgDB
    OpenSceneGraph::osgViewer
    OpenSceneGraph::osgProducer
    OpenThreads::OpenThreads
)

# Install target
install(TARGETS satellite_viewer DESTINATION bin)