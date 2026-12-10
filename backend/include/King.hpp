#pragma once
#include "Piece.hpp"


class King : public Piece {
public:
    King(Team t, int r, int c) : Piece(t, r, c) {}

    bool valid_move(int p, int q) const override;
    Role getRole() const override;
};