#ifndef PATHFINDER_H
#define PATHFINDER_H

#include "Grid.h"
#include <vector>
#include <queue>
#include <functional>
#include <cmath>

enum class Algorithm {
    A_STAR,
    DIJKSTRA,
    BFS,
    DFS
};

class Pathfinder {
public:
    Pathfinder(Grid* grid);

    bool findPath(Algorithm algorithm);
    void setVisualizationCallback(std::function<void()> callback);
    void setStepDelay(int milliseconds);

    std::vector<std::pair<int, int>> getPath() const { return path; }
    int getNodesExplored() const { return nodesExplored; }
    float getPathLength() const { return pathLength; }

private:
    Grid* grid;
    std::vector<std::pair<int, int>> path;
    int nodesExplored;
    float pathLength;
    std::function<void()> visualizationCallback;
    int stepDelay;

    bool aStar();
    bool dijkstra();
    bool bfs();
    bool dfs();

    void reconstructPath(Cell* endCell);
    float heuristic(int x1, int y1, int x2, int y2);
    float distance(int x1, int y1, int x2, int y2);

    struct CompareFCost {
        bool operator()(Cell* a, Cell* b) {
            return a->fCost > b->fCost;
        }
    };
};

#endif
