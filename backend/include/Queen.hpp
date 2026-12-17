#pragma once
#include "Types.hpp"
#include "Piece.hpp"
#include <iostream>

class Queen : public Piece {

public:
    // Constructor for Bishop
    Queen(Team t, int r, int c) : Piece(t,r,c) {}

    // Virtual Overrides
    ~Queen() override;
    bool valid_move(int p, int q, Board& b) const override;
    Piece* movePiece (int p , int q , Board& b ) override;
    bool pathClear(int p , int q , Board& b) const override;
    // Getter Functions for Board Class 
    Role getRole() const override;
};