#pragma once
#include "Types.hpp"
#include "Piece.hpp"
#include <iostream>

class Bishop : public Piece {

public:
    // Constructor for Bishop
    Bishop(Team t, int r, int c) : Piece(t,r,c) {}
    // Virtual Overrides
    ~Bishop() override;
    bool valid_move(int p, int q, Board& b) const override;
    bool pathClear(int p , int q , Board& b) const override;
    Piece* movePiece( int p , int q , Board& b) override;
    // Getter Functions for Board Class 
    Role getRole() const override;
};