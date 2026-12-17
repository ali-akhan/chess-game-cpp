#pragma once
#include "Board.hpp"
#include "Piece.hpp"


class Pawn : public Piece {
public:
    Pawn(Team t, int r, int c) : Piece(t, r, c) {}

    bool valid_move(int p, int q, Board& b) const override;
    Piece* movePiece( int p , int q , Board& b) override;
    bool pathClear(int p , int q , Board& b) const override;
    Role getRole() const override;
};