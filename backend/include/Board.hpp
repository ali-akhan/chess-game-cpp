#pragma once
#include "Piece.hpp"
#include "Rook.hpp"
#include "Bishop.hpp"
#include "Queen.hpp"

class Board {
private:
    Piece* board[8][8];

public:
    friend class Rook;
    friend class Bishop;
    friend class Queen;
    friend class Knight;

    Board();                                   // empty board: all 64 squares nullptr
    ~Board();                                  // deletes every piece still on the board
    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;

    void setup();                              // places the 32 pieces (White rows 0-1, Black rows 6-7)

};