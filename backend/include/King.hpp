#pragma once
#include "Piece.hpp"
#include "Player.hpp"


class King : public Piece {
    int move_count = 0;                 // per king (was static, shared by both kings)
public:
    King(Team t, int r, int c) : Piece(t, r, c) {}

    bool valid_move(int p, int q, Board& b) const override;
    bool pathClear(int p , int q , Board& b) const override;
    bool inCheck(int p , int q , Board& b);   // non-const: briefly moves the king on the board
    Piece* movePiece (int p , int q , Board& b) override;
    Role getRole() const override;
};