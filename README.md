# Satellite Earth Orbit Visualization

A 3D visualization of a satellite orbiting around Earth, built with OpenSceneGraph.

## Features

- **Earth**: Blue sphere at the center
- **Satellite**: Gray cube orbiting Earth
- **Orbit Path**: White circular path showing the orbit trajectory
- **Animation**: Satellite completes one orbit every 10 seconds
- **Interactive**: Full 3D camera controls

## Requirements

- CMake 3.10 or higher
- C++17 compiler
- OpenSceneGraph 3.4 or higher
  - libopenscenegraph-dev
  - libopenthreads-dev

## Build Instructions

### Install Dependencies (Ubuntu/Debian)

```bash
sudo apt-get update
sudo apt-get install cmake g++ libopenscenegraph-dev libopenthreads-dev
```

### Build the Project

```bash
# Clone the repository
git clone https://github.com/jiaozilong/satellite-earth-osg.git
cd satellite-earth-osg

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
make
```

### Run the Visualization

```bash
./satellite_viewer
```

## Controls

| Input | Action |
|-------|--------|
| Left Mouse | Rotate view |
| Right Mouse | Zoom in/out |
| Middle Mouse | Pan view |
| Space | Reset camera |
| Esc | Exit |

## Project Structure

```
satellite-earth-osg/
├── CMakeLists.txt    # CMake build configuration
├── main.cpp          # Main source code
└── README.md         # This file
```

## Visualization Details

- **Earth Radius**: 2.0 units (blue sphere)
- **Satellite Size**: 0.4 units (cube)
- **Orbit Radius**: 5.0 units
- **Orbit Period**: 10 seconds
- **Camera**: Initial position at (0, -15, 8)

## License

MIT License