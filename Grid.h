#ifndef GRID_H
#define GRID_H

#include <vector>
#include <utility>

enum class CellType {
    EMPTY,
    WALL,
    START,
    END,
    PATH,
    VISITED,
    FRONTIER
};

struct Cell {
    CellType type;
    int x, y;
    float gCost;
    float hCost;
    float fCost;
    Cell* parent;

    Cell(int x = 0, int y = 0)
        : type(CellType::EMPTY), x(x), y(y),
          gCost(0), hCost(0), fCost(0), parent(nullptr) {}

    void calculateFCost() {
        fCost = gCost + hCost;
    }
};

class Grid {
public:
    Grid(int width, int height, int cellSize);

    void reset();
    void clearPath();
    void setCellType(int x, int y, CellType type);
    CellType getCellType(int x, int y) const;
    Cell* getCell(int x, int y);

    void setStart(int x, int y);
    void setEnd(int x, int y);
    void toggleWall(int x, int y);

    std::pair<int, int> getStart() const { return start; }
    std::pair<int, int> getEnd() const { return end; }

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getCellSize() const { return cellSize; }

    std::vector<std::pair<int, int>> getNeighbors(int x, int y) const;

private:
    int width, height, cellSize;
    std::vector<std::vector<Cell>> cells;
    std::pair<int, int> start;
    std::pair<int, int> end;

    bool isValid(int x, int y) const;
};

#endif
