#ifndef STATE_TEMPLATES_H
#define STATE_TEMPLATES_H

#include "RubiksCube.h"
#include <unordered_map>

struct CubeHash {
    size_t operator()(const RubiksCube* cube) const {
        std::string representation = "";
        for (int f = 0; f < 6; ++f) {
            for (unsigned r = 0; r < 3; ++r) {
                for (unsigned c = 0; c < 3; ++c) {
                    representation += cube->getColorLetter(cube->getColor(static_cast<RubiksCube::FACE>(f), r, c));
                }
            }
        }
        return std::hash<std::string>{}(representation);
    }
};

struct CubeEquals {
    bool operator()(const RubiksCube* lhs, const RubiksCube* rhs) const {
        for (int f = 0; f < 6; ++f) {
            for (unsigned r = 0; r < 3; ++r) {
                for (unsigned c = 0; c < 3; ++c) {
                    if (lhs->getColor(static_cast<RubiksCube::FACE>(f), r, c) != 
                        rhs->getColor(static_cast<RubiksCube::FACE>(f), r, c)) return false;
                }
            }
        }
        return true;
    }
};

#endif