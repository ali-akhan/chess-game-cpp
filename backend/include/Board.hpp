#pragma once

class Piece;      // forward declaration only: Board just stores Piece*, and Piece.hpp includes this file

class Board {
private:
    Piece* board[8][8];

public:
    friend class Piece;
    friend class Rook;
    friend class Bishop;
    friend class Queen;
    friend class Knight;
    friend class Pawn;
    friend class King;
    friend class Game;

    Board();                                   // empty board: all 64 squares nullptr
    ~Board();                                  // deletes every piece still on the board
    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;

    void clear();                              // deletes every piece and empties all 64 squares
    void setup();                              // places the 32 pieces (White rows 0-1, Black rows 6-7)

    // Read access (nullptr if the square is empty or off the board)
    Piece* getPiece(int r, int c) const;
};
