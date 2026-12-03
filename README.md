# Pathfinding Visualizer

A real-time interactive pathfinding visualization tool built with C++ and SFML. Visualize and compare popular pathfinding algorithms including A*, Dijkstra's, BFS, and DFS on a customizable grid.

## Features

- **Multiple Algorithms**:
  - A* (A-Star) - Optimal pathfinding with heuristic
  - Dijkstra's Algorithm - Guaranteed shortest path
  - Breadth-First Search (BFS) - Unweighted shortest path
  - Depth-First Search (DFS) - Explores depth-first

- **Interactive Grid**:
  - Click and drag to draw walls
  - Set start and end points
  - Erase walls with erase mode
  - Real-time visualization of algorithm progress

- **Visual Feedback**:
  - Green: Start point
  - Red: End point
  - Black: Walls/Obstacles
  - Light Blue: Visited nodes
  - Pale Blue: Frontier/Open nodes
  - Yellow/Gold: Final path

- **Performance Metrics**:
  - Nodes explored count
  - Path length calculation
  - Adjustable visualization speed

## Prerequisites

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install build-essential cmake libsfml-dev
```

### macOS
```bash
brew install cmake sfml
```

### Windows
1. Install [CMake](https://cmake.org/download/)
2. Install [SFML](https://www.sfml-dev.org/download.php)
3. Install a C++ compiler (Visual Studio, MinGW, etc.)

## Building the Project

1. Clone or navigate to the project directory:
```bash
cd cpp-pathfinding
```

2. Create a build directory and navigate to it:
```bash
mkdir -p build
cd build
```

3. Generate build files with CMake:
```bash
cmake ..
```

4. Build the project:
```bash
make
```

## Running the Application

After building, run the executable:

```bash
./pathfinding_visualizer
```

## Controls

### Keyboard Controls
- **S** - Set Start Point mode
- **E** - Set End Point mode
- **W** - Draw Walls mode (click and drag)
- **R** - Erase mode (remove walls)
- **SPACE** - Run the selected pathfinding algorithm
- **C** - Clear the current path (keeps walls and points)
- **X** - Reset the entire grid
- **1** - Select A* algorithm
- **2** - Select Dijkstra's algorithm
- **3** - Select BFS algorithm
- **4** - Select DFS algorithm

### Mouse Controls
- **Left Click** - Place start/end point or draw/erase walls (depending on mode)
- **Click and Drag** - Draw continuous walls or erase multiple cells
- **Button Clicks** - Use the UI buttons on the right side of the window

## How to Use

1. **Set Start Point**: Press 'S' or click "Set Start" button, then click on the grid
2. **Set End Point**: Press 'E' or click "Set End" button, then click on the grid
3. **Draw Obstacles**: Press 'W' or click "Draw Walls", then click and drag on the grid
4. **Select Algorithm**: Press 1-4 or click the algorithm button (A*, Dijkstra, BFS, DFS)
5. **Run Pathfinding**: Press SPACE or click "Run" button
6. **Adjust Speed**: Click "Speed" button to cycle between Fast/Medium/Slow
7. **Clear or Reset**: Press 'C' to clear path only, or 'X' to reset everything

## Algorithm Comparisons

### A* (A-Star)
- **Best for**: Finding optimal paths efficiently
- **Pros**: Fast and optimal, uses heuristic to guide search
- **Cons**: Requires heuristic function
- **Time Complexity**: O(b^d) where b is branching factor

### Dijkstra's Algorithm
- **Best for**: Guaranteed shortest path in weighted graphs
- **Pros**: Always finds shortest path, no heuristic needed
- **Cons**: Slower than A*, explores more nodes
- **Time Complexity**: O((V + E) log V)

### Breadth-First Search (BFS)
- **Best for**: Unweighted graphs, exploring all options equally
- **Pros**: Simple, guarantees shortest path in unweighted graphs
- **Cons**: Uses more memory, slower on large grids
- **Time Complexity**: O(V + E)

### Depth-First Search (DFS)
- **Best for**: Exploring all paths, maze generation
- **Pros**: Memory efficient, simple implementation
- **Cons**: Does not guarantee shortest path
- **Time Complexity**: O(V + E)

## Project Structure

```
cpp-pathfinding/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── include/                # Header files
│   ├── Grid.h             # Grid data structure
│   ├── Pathfinder.h       # Pathfinding algorithms
│   └── Visualizer.h       # SFML visualization
├── src/                    # Source files
│   ├── Grid.cpp
│   ├── Pathfinder.cpp
│   ├── Visualizer.cpp
│   └── main.cpp           # Application entry point
└── build/                  # Build directory (generated)
```

## Troubleshooting

### Font Not Found Error
If you see "Failed to load font" error, the application will still work but UI text won't display. To fix:

**Linux**: Install DejaVu fonts
```bash
sudo apt-get install fonts-dejavu
```

**macOS/Windows**: Update the font path in `src/Visualizer.cpp` line 15 to point to a valid font file on your system.

### SFML Not Found
Make sure SFML is properly installed and CMake can find it. You may need to set the SFML path:
```bash
cmake .. -DSFML_DIR=/path/to/sfml
```

## Performance Tips

- For large grids, use Fast speed mode
- A* typically explores fewer nodes than other algorithms
- DFS may take longer on complex mazes
- Diagonal movement is enabled by default (8-directional)

## License

This project is open source and available for educational purposes.

## Future Enhancements

Potential features to add:
- Maze generation algorithms
- Bidirectional search
- Jump Point Search (JPS)
- Weighted terrain costs
- Save/load grid configurations
- Algorithm performance comparison mode

## Contributing

Feel free to fork, modify, and submit pull requests to improve this visualizer!
