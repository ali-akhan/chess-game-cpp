#pragma once
#include "Piece.hpp"
#include "Rook.hpp"
#include "Bishop.hpp"
#include "Queen.hpp"

class Board {
private:
    Piece* board[8][8];

    bool in_bounds(int row, int col) const;

public:
    friend class Rook;
    friend class Bishop;
    friend class Queen;
    
    Board();                                   // empty board: all 64 squares nullptr
    ~Board();                                  // deletes every piece still on the board
    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;

    void setup();                              // places the 32 pieces (White rows 0-1, Black rows 6-7)

    // Read access
    const Piece* getPiece(int row, int col) const;   // nullptr if empty or out of range
    bool is_emptySquare(int row, int col) const;

    // Non-mutating: board-level legality of a move. Checks bounds, a piece exists at
    // the source, the destination isn't own team, the piece's valid_move pattern,
    // path clearance (Rook, Bishop, Queen, pawn double step), and the pawn
    // capture/straight rules. Does NOT check whose turn it is or whether the move
    // leaves the king in check; those belong to Game.
    bool is_legalMove(int fromRow, int fromCol, int toRow, int toCol) const;

    // Calls is_legalMove; if illegal, throws std::invalid_argument and changes
    // nothing. Otherwise: deletes any captured piece, places the mover on the
    // destination, updates the piece's own position, nulls the source square.
    void movePiece(int fromRow, int fromCol, int toRow, int toCol);
};