#include "Pathfinder.h"
#include <algorithm>
#include <set>
#include <stack>
#include <thread>
#include <chrono>

Pathfinder::Pathfinder(Grid* grid)
    : grid(grid), nodesExplored(0), pathLength(0), stepDelay(10) {}

void Pathfinder::setVisualizationCallback(std::function<void()> callback) {
    visualizationCallback = callback;
}

void Pathfinder::setStepDelay(int milliseconds) {
    stepDelay = milliseconds;
}

bool Pathfinder::findPath(Algorithm algorithm) {
    grid->clearPath();
    path.clear();
    nodesExplored = 0;
    pathLength = 0;

    bool found = false;

    switch (algorithm) {
        case Algorithm::A_STAR:
            found = aStar();
            break;
        case Algorithm::DIJKSTRA:
            found = dijkstra();
            break;
        case Algorithm::BFS:
            found = bfs();
            break;
        case Algorithm::DFS:
            found = dfs();
            break;
    }

    return found;
}

float Pathfinder::heuristic(int x1, int y1, int x2, int y2) {
    return std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

float Pathfinder::distance(int x1, int y1, int x2, int y2) {
    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);
    if (dx == 1 && dy == 1) {
        return 1.414f;
    }
    return 1.0f;
}

void Pathfinder::reconstructPath(Cell* endCell) {
    path.clear();
    pathLength = 0;

    Cell* current = endCell;
    while (current != nullptr) {
        path.push_back({current->x, current->y});
        if (current->parent != nullptr) {
            pathLength += distance(current->x, current->y, current->parent->x, current->parent->y);
        }
        current = current->parent;
    }

    std::reverse(path.begin(), path.end());

    for (const auto& pos : path) {
        if (grid->getCellType(pos.first, pos.second) != CellType::START &&
            grid->getCellType(pos.first, pos.second) != CellType::END) {
            grid->setCellType(pos.first, pos.second, CellType::PATH);
        }
    }
}

bool Pathfinder::aStar() {
    auto start = grid->getStart();
    auto end = grid->getEnd();

    if (start.first == -1 || end.first == -1) return false;

    std::priority_queue<Cell*, std::vector<Cell*>, CompareFCost> openList;
    std::set<Cell*> closedList;

    Cell* startCell = grid->getCell(start.first, start.second);
    startCell->gCost = 0;
    startCell->hCost = heuristic(start.first, start.second, end.first, end.second);
    startCell->calculateFCost();

    openList.push(startCell);

    while (!openList.empty()) {
        Cell* current = openList.top();
        openList.pop();

        if (current->x == end.first && current->y == end.second) {
            reconstructPath(current);
            return true;
        }

        closedList.insert(current);
        nodesExplored++;

        if (current->type != CellType::START && current->type != CellType::END) {
            grid->setCellType(current->x, current->y, CellType::VISITED);
        }

        if (visualizationCallback && nodesExplored % 5 == 0) {
            visualizationCallback();
            std::this_thread::sleep_for(std::chrono::milliseconds(stepDelay));
        }

        auto neighbors = grid->getNeighbors(current->x, current->y);
        for (const auto& neighbor : neighbors) {
            Cell* neighborCell = grid->getCell(neighbor.first, neighbor.second);

            if (closedList.find(neighborCell) != closedList.end()) {
                continue;
            }

            float tentativeGCost = current->gCost + distance(current->x, current->y, neighbor.first, neighbor.second);

            if (tentativeGCost < neighborCell->gCost || neighborCell->gCost == 0) {
                neighborCell->parent = current;
                neighborCell->gCost = tentativeGCost;
                neighborCell->hCost = heuristic(neighbor.first, neighbor.second, end.first, end.second);
                neighborCell->calculateFCost();

                openList.push(neighborCell);

                if (neighborCell->type != CellType::START && neighborCell->type != CellType::END) {
                    grid->setCellType(neighbor.first, neighbor.second, CellType::FRONTIER);
                }
            }
        }
    }

    return false;
}

bool Pathfinder::dijkstra() {
    auto start = grid->getStart();
    auto end = grid->getEnd();

    if (start.first == -1 || end.first == -1) return false;

    std::priority_queue<Cell*, std::vector<Cell*>, CompareFCost> openList;
    std::set<Cell*> closedList;

    Cell* startCell = grid->getCell(start.first, start.second);
    startCell->gCost = 0;
    startCell->fCost = 0;

    openList.push(startCell);

    while (!openList.empty()) {
        Cell* current = openList.top();
        openList.pop();

        if (current->x == end.first && current->y == end.second) {
            reconstructPath(current);
            return true;
        }

        closedList.insert(current);
        nodesExplored++;

        if (current->type != CellType::START && current->type != CellType::END) {
            grid->setCellType(current->x, current->y, CellType::VISITED);
        }

        if (visualizationCallback && nodesExplored % 5 == 0) {
            visualizationCallback();
            std::this_thread::sleep_for(std::chrono::milliseconds(stepDelay));
        }

        auto neighbors = grid->getNeighbors(current->x, current->y);
        for (const auto& neighbor : neighbors) {
            Cell* neighborCell = grid->getCell(neighbor.first, neighbor.second);

            if (closedList.find(neighborCell) != closedList.end()) {
                continue;
            }

            float tentativeGCost = current->gCost + distance(current->x, current->y, neighbor.first, neighbor.second);

            if (tentativeGCost < neighborCell->gCost || neighborCell->gCost == 0) {
                neighborCell->parent = current;
                neighborCell->gCost = tentativeGCost;
                neighborCell->fCost = tentativeGCost;

                openList.push(neighborCell);

                if (neighborCell->type != CellType::START && neighborCell->type != CellType::END) {
                    grid->setCellType(neighbor.first, neighbor.second, CellType::FRONTIER);
                }
            }
        }
    }

    return false;
}

bool Pathfinder::bfs() {
    auto start = grid->getStart();
    auto end = grid->getEnd();

    if (start.first == -1 || end.first == -1) return false;

    std::queue<Cell*> queue;
    std::set<Cell*> visited;

    Cell* startCell = grid->getCell(start.first, start.second);
    queue.push(startCell);
    visited.insert(startCell);

    while (!queue.empty()) {
        Cell* current = queue.front();
        queue.pop();

        if (current->x == end.first && current->y == end.second) {
            reconstructPath(current);
            return true;
        }

        nodesExplored++;

        if (current->type != CellType::START && current->type != CellType::END) {
            grid->setCellType(current->x, current->y, CellType::VISITED);
        }

        if (visualizationCallback && nodesExplored % 5 == 0) {
            visualizationCallback();
            std::this_thread::sleep_for(std::chrono::milliseconds(stepDelay));
        }

        auto neighbors = grid->getNeighbors(current->x, current->y);
        for (const auto& neighbor : neighbors) {
            Cell* neighborCell = grid->getCell(neighbor.first, neighbor.second);

            if (visited.find(neighborCell) == visited.end()) {
                neighborCell->parent = current;
                queue.push(neighborCell);
                visited.insert(neighborCell);

                if (neighborCell->type != CellType::START && neighborCell->type != CellType::END) {
                    grid->setCellType(neighbor.first, neighbor.second, CellType::FRONTIER);
                }
            }
        }
    }

    return false;
}

bool Pathfinder::dfs() {
    auto start = grid->getStart();
    auto end = grid->getEnd();

    if (start.first == -1 || end.first == -1) return false;

    std::stack<Cell*> stack;
    std::set<Cell*> visited;

    Cell* startCell = grid->getCell(start.first, start.second);
    stack.push(startCell);

    while (!stack.empty()) {
        Cell* current = stack.top();
        stack.pop();

        if (visited.find(current) != visited.end()) {
            continue;
        }

        visited.insert(current);

        if (current->x == end.first && current->y == end.second) {
            reconstructPath(current);
            return true;
        }

        nodesExplored++;

        if (current->type != CellType::START && current->type != CellType::END) {
            grid->setCellType(current->x, current->y, CellType::VISITED);
        }

        if (visualizationCallback && nodesExplored % 5 == 0) {
            visualizationCallback();
            std::this_thread::sleep_for(std::chrono::milliseconds(stepDelay));
        }

        auto neighbors = grid->getNeighbors(current->x, current->y);
        for (const auto& neighbor : neighbors) {
            Cell* neighborCell = grid->getCell(neighbor.first, neighbor.second);

            if (visited.find(neighborCell) == visited.end()) {
                neighborCell->parent = current;
                stack.push(neighborCell);

                if (neighborCell->type != CellType::START && neighborCell->type != CellType::END) {
                    grid->setCellType(neighbor.first, neighbor.second, CellType::FRONTIER);
                }
            }
        }
    }

    return false;
}
