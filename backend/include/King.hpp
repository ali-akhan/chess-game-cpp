#pragma once
#include "Piece.hpp"
#include "Player.hpp"


class King : public Piece {
    static inline int move_count=0;
public:
    King(Team t, int r, int c) : Piece(t, r, c) {}

    bool valid_move(int p, int q, Board& b) const override;
    bool pathClear(int p , int q , Board& b) const override;
    bool inCheck(int p , int q , Board& b) const ;
    void movePiece (int p , int q , Board& b) override;
    Role getRole() const override;
};