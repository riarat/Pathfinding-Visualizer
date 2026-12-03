#include "Grid.h"

Grid::Grid(int width, int height, int cellSize)
    : width(width), height(height), cellSize(cellSize), start({-1, -1}), end({-1, -1}) {
    cells.resize(height);
    for (int y = 0; y < height; ++y) {
        cells[y].resize(width);
        for (int x = 0; x < width; ++x) {
            cells[y][x] = Cell(x, y);
        }
    }
}

void Grid::reset() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            cells[y][x].type = CellType::EMPTY;
            cells[y][x].gCost = 0;
            cells[y][x].hCost = 0;
            cells[y][x].fCost = 0;
            cells[y][x].parent = nullptr;
        }
    }
    start = {-1, -1};
    end = {-1, -1};
}

void Grid::clearPath() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (cells[y][x].type == CellType::PATH ||
                cells[y][x].type == CellType::VISITED ||
                cells[y][x].type == CellType::FRONTIER) {
                cells[y][x].type = CellType::EMPTY;
            }
            cells[y][x].gCost = 0;
            cells[y][x].hCost = 0;
            cells[y][x].fCost = 0;
            cells[y][x].parent = nullptr;
        }
    }
}

void Grid::setCellType(int x, int y, CellType type) {
    if (isValid(x, y)) {
        cells[y][x].type = type;
    }
}

CellType Grid::getCellType(int x, int y) const {
    if (isValid(x, y)) {
        return cells[y][x].type;
    }
    return CellType::WALL;
}

Cell* Grid::getCell(int x, int y) {
    if (isValid(x, y)) {
        return &cells[y][x];
    }
    return nullptr;
}

void Grid::setStart(int x, int y) {
    if (isValid(x, y)) {
        if (start.first != -1 && start.second != -1) {
            cells[start.second][start.first].type = CellType::EMPTY;
        }
        start = {x, y};
        cells[y][x].type = CellType::START;
    }
}

void Grid::setEnd(int x, int y) {
    if (isValid(x, y)) {
        if (end.first != -1 && end.second != -1) {
            cells[end.second][end.first].type = CellType::EMPTY;
        }
        end = {x, y};
        cells[y][x].type = CellType::END;
    }
}

void Grid::toggleWall(int x, int y) {
    if (isValid(x, y)) {
        if (cells[y][x].type == CellType::EMPTY) {
            cells[y][x].type = CellType::WALL;
        } else if (cells[y][x].type == CellType::WALL) {
            cells[y][x].type = CellType::EMPTY;
        }
    }
}

std::vector<std::pair<int, int>> Grid::getNeighbors(int x, int y) const {
    std::vector<std::pair<int, int>> neighbors;

    const int dx[] = {0, 1, 0, -1, 1, 1, -1, -1};
    const int dy[] = {-1, 0, 1, 0, -1, 1, 1, -1};

    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (isValid(nx, ny) && cells[ny][nx].type != CellType::WALL) {
            neighbors.push_back({nx, ny});
        }
    }

    return neighbors;
}

bool Grid::isValid(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}
