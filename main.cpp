#include "Visualizer.h"
#include <iostream>

int main() {
    try {
        std::cout << "=== AI Pathfinding Visualizer ===" << std::endl;
        std::cout << "\nStarting application..." << std::endl;
        std::cout << "\nControls:" << std::endl;
        std::cout << "  S - Set Start Point" << std::endl;
        std::cout << "  E - Set End Point" << std::endl;
        std::cout << "  W - Draw Walls (click and drag)" << std::endl;
        std::cout << "  R - Erase Walls" << std::endl;
        std::cout << "  SPACE - Run Pathfinding" << std::endl;
        std::cout << "  C - Clear Path" << std::endl;
        std::cout << "  X - Reset Grid" << std::endl;
        std::cout << "  1-4 - Select Algorithm (A*, Dijkstra, BFS, DFS)" << std::endl;
        std::cout << "\nYou can also use the buttons on the right side of the window." << std::endl;
        std::cout << "\n================================\n" << std::endl;

        const int WINDOW_WIDTH = 1200;
        const int WINDOW_HEIGHT = 800;
        const int GRID_WIDTH = 50;
        const int GRID_HEIGHT = 40;

        Visualizer visualizer(WINDOW_WIDTH, WINDOW_HEIGHT, GRID_WIDTH, GRID_HEIGHT);
        visualizer.run();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
