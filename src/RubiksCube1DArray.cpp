#include "../include/RubiksCube.h"

class RubiksCube1DArray : public RubiksCube {
private:
    COLOR cube[54];

    inline unsigned getFlatIndex(FACE face, unsigned row, unsigned col) const {
        return (static_cast<int>(face) * 9) + (row * 3) + col;
    }

public:
    RubiksCube1DArray() {
        for(int f=0; f<6; ++f)
            for(int r=0; r<3; ++r)
                for(int c=0; c<3; ++c)
                    cube[getFlatIndex(static_cast<FACE>(f), r, c)] = static_cast<COLOR>(f);
    }

    COLOR getColor(FACE face, unsigned row, unsigned col) const override {
        return cube[getFlatIndex(face, row, col)];
    }

    bool isSolved() const override {
        for(unsigned i = 0; i < 54; ++i) {
            if(cube[i] != static_cast<COLOR>(i / 9)) return false;
        }
        return true;
    }

    RubiksCube& u() override {
        COLOR temp0 = cube[getFlatIndex(FACE::LEFT, 0, 0)];
        COLOR temp1 = cube[getFlatIndex(FACE::LEFT, 0, 1)];
        COLOR temp2 = cube[getFlatIndex(FACE::LEFT, 0, 2)];

        for(int i=0; i<3; ++i) {
            cube[getFlatIndex(FACE::LEFT, 0, i)] = cube[getFlatIndex(FACE::FRONT, 0, i)];
            cube[getFlatIndex(FACE::FRONT, 0, i)] = cube[getFlatIndex(FACE::RIGHT, 0, i)];
            cube[getFlatIndex(FACE::RIGHT, 0, i)] = cube[getFlatIndex(FACE::BACK, 0, i)];
        }
        cube[getFlatIndex(FACE::BACK, 0, 0)] = temp0;
        cube[getFlatIndex(FACE::BACK, 0, 1)] = temp1;
        cube[getFlatIndex(FACE::BACK, 0, 2)] = temp2;
        return *this;
    }
    RubiksCube& uPrime() override { u(); u(); return u(); }
    RubiksCube& u2() override { u(); return u(); }

    RubiksCube& l() override { return *this; } RubiksCube& lPrime() override { return *this; } RubiksCube& l2() override { return *this; }
    RubiksCube& f() override { return *this; } RubiksCube& fPrime() override { return *this; } RubiksCube& f2() override { return *this; }
    RubiksCube& r() override { return *this; } RubiksCube& rPrime() override { return *this; } RubiksCube& r2() override { return *this; }
    RubiksCube& b() override { return *this; } RubiksCube& bPrime() override { return *this; } RubiksCube& b2() override { return *this; }
    RubiksCube& d() override { return *this; } RubiksCube& dPrime() override { return *this; } RubiksCube& d2() override { return *this; }

    RubiksCube& move(MOVE ind) override { switch(ind) { case MOVE::U: return u(); case MOVE::U_PRIME: return uPrime(); case MOVE::U2: return u2(); default: return *this; } }
    RubiksCube& invert(MOVE ind) override { switch(ind) { case MOVE::U: return uPrime(); case MOVE::U_PRIME: return u(); case MOVE::U2: return u2(); default: return *this; } }
};