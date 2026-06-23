#include "RubiksCube3DArray.cpp"
#include "RubiksCube1DArray.cpp"
#include "Solvers.h"
#include <chrono>

int main() {
    RubiksCube3DArray cube3D;
    RubiksCube1DArray cube1D;

    unsigned shuffleDepth = 4;
    std::cout << "[System Setup] Shuffling data representations uniformly to depth: " << shuffleDepth << "\n";
    
    auto trackingMoves = cube1D.randomShuffle(shuffleDepth);
    for(auto m : trackingMoves) cube3D.move(m);

    std::cout << "\n--- Scrambled State Blueprint View ---\n";
    cube1D.print();

    RubiksCubeSolver pipelineSolver;
    
    std::cout << "\n[Engine Run] Initializing IDDFS Solvers Logic Tracking Upward...\n";
    auto startTime = std::chrono::high_resolution_clock::now();
    auto trackingInversions = pipelineSolver.solveIDDFS(&cube1D, 6);
    auto endTime = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> executionTime = endTime - startTime;

    std::cout << "Success! Target hit in " << trackingInversions.size() << " computational execution turns.\n";
    std::cout << "Required Solution Strategy path operations: ";
    for(auto m : trackingInversions) std::cout << cube1D.getMoveString(m) << " ";
    std::cout << "\nExecution Processing Duration time: " << executionTime.count() << " ms\n";

    return 0;
}