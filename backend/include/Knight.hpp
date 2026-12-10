#pragma once
#include "Types.hpp"
#include "Piece.hpp"
#include <iostream>

class Knight : public Piece {

public:
    // Constructor for Bishop
    Knight(Team t, int r, int c) : Piece(t,r,c) {}

    // Virtual Overrides
    ~Knight() override;
    bool valid_move(int p, int q) const override;
    
    // Getter Functions for Board Class 
    Role getRole() const override;
};