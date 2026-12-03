#ifndef VISUALIZER_H
#define VISUALIZER_H

#include "Grid.h"
#include "Pathfinder.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <thread>

enum class Mode {
    SET_START,
    SET_END,
    DRAW_WALLS,
    ERASE_WALLS
};

class Visualizer {
public:
    Visualizer(int windowWidth, int windowHeight, int gridWidth, int gridHeight);
    ~Visualizer();

    void run();

private:
    sf::RenderWindow window;
    Grid grid;
    Pathfinder pathfinder;
    Mode currentMode;
    Algorithm currentAlgorithm;
    bool isRunning;
    bool isMousePressed;
    int stepDelay;
    std::thread* pathfindingThread;

    sf::Font font;
    std::vector<sf::Text> uiTexts;
    std::vector<sf::RectangleShape> buttons;

    void handleEvents();
    void update();
    void render();
    void renderGrid();
    void renderUI();

    sf::Color getCellColor(CellType type);
    void handleMouseClick(int mouseX, int mouseY);
    void handleMouseDrag(int mouseX, int mouseY);
    void handleKeyPress(sf::Keyboard::Key key);

    void startPathfinding();
    void visualizationStep();

    void createUI();
    int getButtonIndex(int mouseX, int mouseY);
};

#endif
