#ifndef RUBIKS_CUBE_H
#define RUBIKS_CUBE_H

#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <ctime>

class RubiksCube {
public:
    enum class FACE { UP, LEFT, FRONT, RIGHT, BACK, DOWN };
    enum class COLOR { WHITE, GREEN, RED, BLUE, ORANGE, YELLOW };
    enum class MOVE {
        U, U_PRIME, U2,
        L, L_PRIME, L2,
        F, F_PRIME, F2,
        R, R_PRIME, R2,
        B, B_PRIME, B2,
        D, D_PRIME, D2
    };

    virtual ~RubiksCube() = default;

    virtual COLOR getColor(FACE face, unsigned row, unsigned col) const = 0;
    virtual bool isSolved() const = 0;

    virtual RubiksCube& move(MOVE ind) = 0;
    virtual RubiksCube& invert(MOVE ind) = 0;

    virtual RubiksCube& u() = 0; virtual RubiksCube& uPrime() = 0; virtual RubiksCube& u2() = 0;
    virtual RubiksCube& l() = 0; virtual RubiksCube& lPrime() = 0; virtual RubiksCube& l2() = 0;
    virtual RubiksCube& f() = 0; virtual RubiksCube& fPrime() = 0; virtual RubiksCube& f2() = 0;
    virtual RubiksCube& r() = 0; virtual RubiksCube& rPrime() = 0; virtual RubiksCube& r2() = 0;
    virtual RubiksCube& b() = 0; virtual RubiksCube& bPrime() = 0; virtual RubiksCube& b2() = 0;
    virtual RubiksCube& d() = 0; virtual RubiksCube& dPrime() = 0; virtual RubiksCube& d2() = 0;

    char getColorLetter(COLOR color) const {
        switch (color) {
            case COLOR::WHITE:  return 'W';
            case COLOR::GREEN:  return 'G';
            case COLOR::RED:    return 'R';
            case COLOR::BLUE:   return 'B';
            case COLOR::ORANGE: return 'O';
            case COLOR::YELLOW: return 'Y';
        }
        return 'U';
    }

    void print() const {
        // Upper Face
        for (unsigned r = 0; r < 3; ++r) {
            std::cout << "      ";
            for (unsigned c = 0; c < 3; ++c) std::cout << getColorLetter(getColor(FACE::UP, r, c)) << " ";
            std::cout << "\n";
        }
        // Middle Belt (Left, Front, Right, Back side-by-side)
        for (unsigned r = 0; r < 3; ++r) {
            for (unsigned f = 1; f <= 4; ++f) {
                for (unsigned c = 0; c < 3; ++c) {
                    std::cout << getColorLetter(getColor(static_cast<FACE>(f), r, c)) << " ";
                }
            }
            std::cout << "\n";
        }
        // Down Face
        for (unsigned r = 0; r < 3; ++r) {
            std::cout << "      ";
            for (unsigned c = 0; c < 3; ++c) std::cout << getColorLetter(getColor(FACE::DOWN, r, c)) << " ";
            std::cout << "\n";
        }
    }

    std::vector<MOVE> randomShuffle(unsigned movesCount) {
        std::vector<MOVE> performedMoves;
        std::mt19937 rng(static_cast<unsigned>(time(nullptr)));
        std::uniform_int_distribution<int> dist(0, 17);

        for (unsigned i = 0; i < movesCount; ++i) {
            MOVE m = static_cast<MOVE>(dist(rng));
            performedMoves.push_back(m);
            move(m);
        }
        return performedMoves;
    }

    std::string getMoveString(MOVE m) const {
        switch(m) {
            case MOVE::U: return "U"; case MOVE::U_PRIME: return "U'"; case MOVE::U2: return "U2";
            case MOVE::L: return "L"; case MOVE::L_PRIME: return "L'"; case MOVE::L2: return "L2";
            case MOVE::F: return "F"; case MOVE::F_PRIME: return "F'"; case MOVE::F2: return "F2";
            case MOVE::R: return "R"; case MOVE::R_PRIME: return "R'"; case MOVE::R2: return "R2";
            case MOVE::B: return "B"; case MOVE::B_PRIME: return "B'"; case MOVE::B2: return "B2";
            case MOVE::D: return "D"; case MOVE::D_PRIME: return "D'"; case MOVE::D2: return "D2";
        }
        return "";
    }
};

#endif