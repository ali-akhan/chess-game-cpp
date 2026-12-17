#pragma once
#include "Piece.hpp"
#include "Types.hpp"

class Rook : public Piece {
public:
    // Constructor for Rook
    Rook(Team t, int r, int c) : Piece(t, r, c){}

    //valid_move function override
    bool valid_move(int p, int q , Board& b) const override;
    Piece* movePiece( int p , int q , Board& b) override;
    bool pathClear(int p , int q , Board& b) const override;
    //Destructor Override
    ~Rook () override;
    
    // Getter Functions for Board Class 
    Role getRole() const override;

};