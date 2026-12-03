#include "Visualizer.h"
#include <iostream>

Visualizer::Visualizer(int windowWidth, int windowHeight, int gridWidth, int gridHeight)
    : window(sf::VideoMode(windowWidth, windowHeight), "AI Pathfinding Visualizer"),
      grid(gridWidth, gridHeight, 20),
      pathfinder(&grid),
      currentMode(Mode::SET_START),
      currentAlgorithm(Algorithm::A_STAR),
      isRunning(false),
      isMousePressed(false),
      stepDelay(10),
      pathfindingThread(nullptr) {

    window.setFramerateLimit(60);

    if (!font.loadFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
        std::cerr << "Failed to load font. UI text will not display." << std::endl;
    }

    pathfinder.setVisualizationCallback([this]() { this->visualizationStep(); });
    pathfinder.setStepDelay(stepDelay);

    createUI();
}

Visualizer::~Visualizer() {
    if (pathfindingThread && pathfindingThread->joinable()) {
        pathfindingThread->join();
        delete pathfindingThread;
    }
}

void Visualizer::createUI() {
    int yOffset = 10;
    int buttonHeight = 40;
    int buttonWidth = 150;
    int spacing = 10;
    int xPos = grid.getWidth() * grid.getCellSize() + 20;

    std::vector<std::string> buttonLabels = {
        "A* Algorithm",
        "Dijkstra",
        "BFS",
        "DFS",
        "Set Start (S)",
        "Set End (E)",
        "Draw Walls (W)",
        "Erase (R)",
        "Run (SPACE)",
        "Clear Path (C)",
        "Reset Grid (X)",
        "Speed: Fast"
    };

    for (size_t i = 0; i < buttonLabels.size(); ++i) {
        sf::RectangleShape button(sf::Vector2f(buttonWidth, buttonHeight));
        button.setPosition(xPos, yOffset + i * (buttonHeight + spacing));
        button.setFillColor(sf::Color(70, 70, 70));
        button.setOutlineThickness(2);
        button.setOutlineColor(sf::Color(100, 100, 100));
        buttons.push_back(button);

        sf::Text text;
        text.setFont(font);
        text.setString(buttonLabels[i]);
        text.setCharacterSize(14);
        text.setFillColor(sf::Color::White);
        text.setPosition(xPos + 10, yOffset + i * (buttonHeight + spacing) + 12);
        uiTexts.push_back(text);
    }

    sf::Text info;
    info.setFont(font);
    info.setString("Instructions:\n\nClick buttons or\nuse keyboard:\n\nS - Set Start\nE - Set End\nW - Draw Walls\nR - Erase\nSPACE - Run\nC - Clear Path\nX - Reset Grid\n\nMouse:\nClick and drag\nto draw");
    info.setCharacterSize(12);
    info.setFillColor(sf::Color::White);
    info.setPosition(xPos, yOffset + buttonLabels.size() * (buttonHeight + spacing) + 30);
    uiTexts.push_back(info);
}

void Visualizer::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

void Visualizer::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }

        if (event.type == sf::Event::KeyPressed) {
            handleKeyPress(event.key.code);
        }

        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                isMousePressed = true;
                int buttonIdx = getButtonIndex(event.mouseButton.x, event.mouseButton.y);
                if (buttonIdx == -1) {
                    handleMouseClick(event.mouseButton.x, event.mouseButton.y);
                } else {
                    switch (buttonIdx) {
                        case 0: currentAlgorithm = Algorithm::A_STAR; break;
                        case 1: currentAlgorithm = Algorithm::DIJKSTRA; break;
                        case 2: currentAlgorithm = Algorithm::BFS; break;
                        case 3: currentAlgorithm = Algorithm::DFS; break;
                        case 4: currentMode = Mode::SET_START; break;
                        case 5: currentMode = Mode::SET_END; break;
                        case 6: currentMode = Mode::DRAW_WALLS; break;
                        case 7: currentMode = Mode::ERASE_WALLS; break;
                        case 8: startPathfinding(); break;
                        case 9: grid.clearPath(); break;
                        case 10: grid.reset(); break;
                        case 11:
                            stepDelay = (stepDelay == 10) ? 50 : ((stepDelay == 50) ? 100 : 10);
                            pathfinder.setStepDelay(stepDelay);
                            uiTexts[11].setString(stepDelay == 10 ? "Speed: Fast" : (stepDelay == 50 ? "Speed: Medium" : "Speed: Slow"));
                            break;
                    }
                }
            }
        }

        if (event.type == sf::Event::MouseButtonReleased) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                isMousePressed = false;
            }
        }

        if (event.type == sf::Event::MouseMoved) {
            if (isMousePressed) {
                handleMouseDrag(event.mouseMove.x, event.mouseMove.y);
            }
        }
    }
}

int Visualizer::getButtonIndex(int mouseX, int mouseY) {
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (buttons[i].getGlobalBounds().contains(mouseX, mouseY)) {
            return i;
        }
    }
    return -1;
}

void Visualizer::handleKeyPress(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::S:
            currentMode = Mode::SET_START;
            break;
        case sf::Keyboard::E:
            currentMode = Mode::SET_END;
            break;
        case sf::Keyboard::W:
            currentMode = Mode::DRAW_WALLS;
            break;
        case sf::Keyboard::R:
            currentMode = Mode::ERASE_WALLS;
            break;
        case sf::Keyboard::Space:
            startPathfinding();
            break;
        case sf::Keyboard::C:
            grid.clearPath();
            break;
        case sf::Keyboard::X:
            grid.reset();
            break;
        case sf::Keyboard::Num1:
            currentAlgorithm = Algorithm::A_STAR;
            break;
        case sf::Keyboard::Num2:
            currentAlgorithm = Algorithm::DIJKSTRA;
            break;
        case sf::Keyboard::Num3:
            currentAlgorithm = Algorithm::BFS;
            break;
        case sf::Keyboard::Num4:
            currentAlgorithm = Algorithm::DFS;
            break;
        default:
            break;
    }
}

void Visualizer::handleMouseClick(int mouseX, int mouseY) {
    int cellSize = grid.getCellSize();
    int x = mouseX / cellSize;
    int y = mouseY / cellSize;

    if (x >= 0 && x < grid.getWidth() && y >= 0 && y < grid.getHeight()) {
        switch (currentMode) {
            case Mode::SET_START:
                grid.setStart(x, y);
                break;
            case Mode::SET_END:
                grid.setEnd(x, y);
                break;
            case Mode::DRAW_WALLS:
                if (grid.getCellType(x, y) == CellType::EMPTY) {
                    grid.toggleWall(x, y);
                }
                break;
            case Mode::ERASE_WALLS:
                if (grid.getCellType(x, y) == CellType::WALL) {
                    grid.toggleWall(x, y);
                }
                break;
        }
    }
}

void Visualizer::handleMouseDrag(int mouseX, int mouseY) {
    int cellSize = grid.getCellSize();
    int x = mouseX / cellSize;
    int y = mouseY / cellSize;

    if (x >= 0 && x < grid.getWidth() && y >= 0 && y < grid.getHeight()) {
        if (currentMode == Mode::DRAW_WALLS) {
            if (grid.getCellType(x, y) == CellType::EMPTY) {
                grid.toggleWall(x, y);
            }
        } else if (currentMode == Mode::ERASE_WALLS) {
            if (grid.getCellType(x, y) == CellType::WALL) {
                grid.toggleWall(x, y);
            }
        }
    }
}

void Visualizer::startPathfinding() {
    if (isRunning) return;

    if (pathfindingThread && pathfindingThread->joinable()) {
        pathfindingThread->join();
        delete pathfindingThread;
    }

    isRunning = true;
    pathfindingThread = new std::thread([this]() {
        bool found = pathfinder.findPath(currentAlgorithm);
        isRunning = false;

        std::string algoName;
        switch (currentAlgorithm) {
            case Algorithm::A_STAR: algoName = "A*"; break;
            case Algorithm::DIJKSTRA: algoName = "Dijkstra"; break;
            case Algorithm::BFS: algoName = "BFS"; break;
            case Algorithm::DFS: algoName = "DFS"; break;
        }

        std::cout << "\n" << algoName << " Algorithm Results:" << std::endl;
        std::cout << "Path found: " << (found ? "Yes" : "No") << std::endl;
        std::cout << "Nodes explored: " << pathfinder.getNodesExplored() << std::endl;
        if (found) {
            std::cout << "Path length: " << pathfinder.getPathLength() << std::endl;
        }
    });
}

void Visualizer::visualizationStep() {
}

void Visualizer::update() {
    for (size_t i = 0; i < buttons.size(); ++i) {
        bool isActive = false;

        if (i == 0 && currentAlgorithm == Algorithm::A_STAR) isActive = true;
        if (i == 1 && currentAlgorithm == Algorithm::DIJKSTRA) isActive = true;
        if (i == 2 && currentAlgorithm == Algorithm::BFS) isActive = true;
        if (i == 3 && currentAlgorithm == Algorithm::DFS) isActive = true;
        if (i == 4 && currentMode == Mode::SET_START) isActive = true;
        if (i == 5 && currentMode == Mode::SET_END) isActive = true;
        if (i == 6 && currentMode == Mode::DRAW_WALLS) isActive = true;
        if (i == 7 && currentMode == Mode::ERASE_WALLS) isActive = true;

        if (isActive) {
            buttons[i].setFillColor(sf::Color(100, 150, 200));
        } else {
            buttons[i].setFillColor(sf::Color(70, 70, 70));
        }
    }
}

void Visualizer::render() {
    window.clear(sf::Color(40, 40, 40));

    renderGrid();
    renderUI();

    window.display();
}

void Visualizer::renderGrid() {
    int cellSize = grid.getCellSize();

    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            sf::RectangleShape cell(sf::Vector2f(cellSize - 1, cellSize - 1));
            cell.setPosition(x * cellSize, y * cellSize);
            cell.setFillColor(getCellColor(grid.getCellType(x, y)));
            window.draw(cell);
        }
    }
}

void Visualizer::renderUI() {
    for (const auto& button : buttons) {
        window.draw(button);
    }

    for (const auto& text : uiTexts) {
        window.draw(text);
    }
}

sf::Color Visualizer::getCellColor(CellType type) {
    switch (type) {
        case CellType::EMPTY:
            return sf::Color(245, 245, 245);
        case CellType::WALL:
            return sf::Color(50, 50, 50);
        case CellType::START:
            return sf::Color(0, 200, 0);
        case CellType::END:
            return sf::Color(200, 0, 0);
        case CellType::PATH:
            return sf::Color(255, 200, 0);
        case CellType::VISITED:
            return sf::Color(135, 206, 250);
        case CellType::FRONTIER:
            return sf::Color(173, 216, 230);
        default:
            return sf::Color::White;
    }
}
