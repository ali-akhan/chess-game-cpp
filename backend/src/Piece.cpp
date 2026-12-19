#include "Piece.hpp"
#include <cstdlib>

//-------------->   MovePiece   <--------------//

// valid_move and pathClear are virtual, so the rules of the actual piece (Rook, Knight...) are used.
Piece* Piece::movePiece(int p, int q, Board& b) {
    if (!valid_move(p, q, b) || !pathClear(p, q, b)) return nullptr;

    b.board[row][col] = nullptr;
    b.board[p][q] = this;
    row = p;
    col = q;
    return this;
}

//-------------->   Shared Path Checks   <--------------//

// Direction of travel along one axis: +1, -1 or 0
static int step(int from, int to) {
    if (to > from) return 1;
    if (to < from) return -1;
    return 0;
}

bool Piece::straightPathClear(int p, int q, Board& b) const {
    if (p < 0 || p > 7 || q < 0 || q > 7) return false;        // Out of Bounds
    if ((p == row) == (q == col)) return false;                // exactly one of row / column must change

    int dr = step(row, p), dc = step(col, q);
    for (int r = row + dr, c = col + dc; r != p || c != q; r += dr, c += dc)
        if (b.board[r][c] != nullptr) return false;
    return true;
}

bool Piece::diagonalPathClear(int p, int q, Board& b) const {
    if (p < 0 || p > 7 || q < 0 || q > 7) return false;        // Out of Bounds
    if (p == row || std::abs(p - row) != std::abs(q - col)) return false;     // not a diagonal

    int dr = step(row, p), dc = step(col, q);
    for (int r = row + dr, c = col + dc; r != p; r += dr, c += dc)
        if (b.board[r][c] != nullptr) return false;
    return true;
}
