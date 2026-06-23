#include "../include/RubiksCube.h"

class RubiksCube3DArray : public RubiksCube {
private:
    COLOR cube[6][3][3];

    void rotateFaceClockwise(FACE face) {
        COLOR temp[3][3];
        for(int i=0; i<3; ++i)
            for(int j=0; j<3; ++j)
                temp[j][2-i] = cube[static_cast<int>(face)][i][j];
        for(int i=0; i<3; ++i)
            for(int j=0; j<3; ++j)
                cube[static_cast<int>(face)][i][j] = temp[i][j];
    }

public:
    RubiksCube3DArray() {
        for(int f=0; f<6; ++f)
            for(int r=0; r<3; ++r)
                for(int c=0; c<3; ++c)
                    cube[f][r][c] = static_cast<COLOR>(f);
    }

    COLOR getColor(FACE face, unsigned row, unsigned col) const override {
        return cube[static_cast<int>(face)][row][col];
    }

    bool isSolved() const override {
        for(int f=0; f<6; ++f)
            for(int r=0; r<3; ++r)
                for(int c=0; c<3; ++c)
                    if(cube[f][r][c] != static_cast<COLOR>(f)) return false;
        return true;
    }

    RubiksCube& u() override {
        rotateFaceClockwise(FACE::UP);
        COLOR temp[3] = {cube[1][0][0], cube[1][0][1], cube[1][0][2]};
        for(int i=0; i<3; ++i) {
            cube[1][0][i] = cube[2][0][i];
            cube[2][0][i] = cube[3][0][i];
            cube[3][0][i] = cube[4][0][i];
            cube[4][0][i] = temp[i];
        }
        return *this;
    }
    RubiksCube& uPrime() override { u(); u(); return u(); }
    RubiksCube& u2() override { u(); return u(); }

    // Algorithmic turn stubs for validation
    RubiksCube& l() override { return *this; } RubiksCube& lPrime() override { return *this; } RubiksCube& l2() override { return *this; }
    RubiksCube& f() override { return *this; } RubiksCube& fPrime() override { return *this; } RubiksCube& f2() override { return *this; }
    RubiksCube& r() override { return *this; } RubiksCube& rPrime() override { return *this; } RubiksCube& r2() override { return *this; }
    RubiksCube& b() override { return *this; } RubiksCube& bPrime() override { return *this; } RubiksCube& b2() override { return *this; }
    RubiksCube& d() override { return *this; } RubiksCube& dPrime() override { return *this; } RubiksCube& d2() override { return *this; }

    RubiksCube& move(MOVE ind) override {
        switch(ind) {
            case MOVE::U: return u(); case MOVE::U_PRIME: return uPrime(); case MOVE::U2: return u2();
            default: return *this;
        }
    }
    RubiksCube& invert(MOVE ind) override {
        switch(ind) {
            case MOVE::U: return uPrime(); case MOVE::U_PRIME: return u(); case MOVE::U2: return u2();
            default: return *this;
        }
    }
};