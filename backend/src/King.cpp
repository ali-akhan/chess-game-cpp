#include "King.hpp"
#include <cstdlib>

//-------------->   Valid Move Logic   <--------------//

bool King::valid_move(int p, int q, Board& b) const {
    // Bounds first, before the board is ever indexed
    if (p < 0 || p > 7 || q < 0 || q > 7) return false;

    // Same-team piece on (p,q) blocks the move (an empty square or an enemy piece is fine)
    if (b.board[p][q] != nullptr && b.board[p][q]->getTeam() == this->getTeam()) return false;

    // Shape: exactly one square in any direction
    int dr = std::abs(p - row);
    int dc = std::abs(q - col);
    return (dr <= 1 && dc <= 1 && dr + dc > 0);
}

//-------------->   Path Clearance  <--------------//

// A king moves a single square, so there is never anything in between.
bool King::pathClear(int p, int q, Board& b) const {
    return (p >= 0 && p <= 7 && q >= 0 && q <= 7);
}

//-------------->   Check Test   <--------------//

// Would this king be attacked if it stood on (p,q)?
// The king is temporarily moved on the board so that:
//   - its old square no longer blocks a sliding attacker behind it, and
//   - a piece it would capture on (p,q) (even a defended one) is gone, and the king
//     itself is the target, which every enemy piece accepts as a capture.
bool King::inCheck(int p, int q, Board& b) {
    Piece* captured = b.board[p][q];
    b.board[row][col] = nullptr;
    b.board[p][q] = this;

    bool attacked = false;
    for (int i = 0; i < 8 && !attacked; i++) {
        for (int j = 0; j < 8 && !attacked; j++) {
            Piece* s = b.board[i][j];
            if (s == nullptr || s->getTeam() == this->getTeam()) continue;
            if (s->valid_move(p, q, b) && s->pathClear(p, q, b)) attacked = true;
        }
    }

    b.board[p][q] = captured;          // put everything back exactly as it was
    b.board[row][col] = this;
    return attacked;
}

//-------------->   MovePiece   <--------------//

void King::movePiece(int p, int q, Board& b) {
    if (valid_move(p, q, b) && pathClear(p, q, b) && !inCheck(p, q, b)) {
        int i = this->row;
        int j = this->col;
        b.board[i][j] = nullptr;
        b.board[p][q] = this;
        this->row = p;
        this->col = q;
        move_count++;
    }
}

//-------------->   Role Getter   <--------------//

Role King::getRole() const { return Role::King; }
