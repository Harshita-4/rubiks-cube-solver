#ifndef SOLVERS_H
#define SOLVERS_H

#include "../include/RubiksCube.h"
#include "../include/StateTemplates.h"
#include <vector>

class RubiksCubeSolver {
private:
    std::vector<RubiksCube::MOVE> solutionMoves;
    bool dfsFound = false;

    void dfsKernel(RubiksCube* cube, unsigned currentDepth, unsigned maxDepth, std::vector<RubiksCube::MOVE>& currentPath) {
        if (cube->isSolved()) {
            solutionMoves = currentPath;
            dfsFound = true;
            return;
        }
        if (currentDepth >= maxDepth || dfsFound) return;

        for (int m = 0; m < 18; ++m) {
            RubiksCube::MOVE activeMove = static_cast<RubiksCube::MOVE>(m);
            cube->move(activeMove);
            currentPath.push_back(activeMove);

            dfsKernel(cube, currentDepth + 1, maxDepth, currentPath);

            currentPath.pop_back();
            cube->invert(activeMove);
            if (dfsFound) return;
        }
    }

public:
    std::vector<RubiksCube::MOVE> solveIDDFS(RubiksCube* initialCube, unsigned maxTargetDepth) {
        for (unsigned depth = 1; depth <= maxTargetDepth; ++depth) {
            solutionMoves.clear();
            dfsFound = false;
            std::vector<RubiksCube::MOVE> workingPath;
            dfsKernel(initialCube, 0, depth, workingPath);
            if (dfsFound) return solutionMoves;
        }
        return {};
    }
};

#endif