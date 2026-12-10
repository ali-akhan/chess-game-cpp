#include "Pawn.hpp"
#include <cstdlib>

bool Pawn::valid_move(int p, int q) const {
    if (p < 0 || p > 7 || q < 0 || q > 7) return false;

    int dir = (getTeam() == Team::White) ? 1 : -1;
    int startRow = (getTeam() == Team::White) ? 1 : 6;

    int forward = (p - row) * dir;   // positive means toward the enemy side
    int dc = std::abs(q - col);

    if (dc == 0 && forward == 1) return true;                    // single step
    if (dc == 0 && forward == 2 && row == startRow) return true; // double step from start
    if (dc == 1 && forward == 1) return true;                    // diagonal: pattern only
    return false;
}

Role Pawn::getRole() const { return Role::Pawn; }