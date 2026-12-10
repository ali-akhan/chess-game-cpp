#include "King.hpp"
#include <cstdlib>

bool King::valid_move(int p, int q) const {
    if (p < 0 || p > 7 || q < 0 || q > 7) return false;
    int dr = std::abs(p - row);
    int dc = std::abs(q - col);
    return (dr <= 1 && dc <= 1) && (dr + dc > 0);
}

Role King::getRole() const { return Role::King; }