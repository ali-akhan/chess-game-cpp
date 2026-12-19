#pragma once
#include "Types.hpp"
#include "Board.hpp"
#include <iostream>


class Piece {
    friend class Game;     // Game needs to undo a move (reset row/col) when it exposes the own king
private:
    const Team team;
    
protected:
    int row;
    int col;
    int moveCount = 0;     // real moves only: Game raises it when a move is committed, never for trial moves

    // Path checks shared by the sliding pieces (Rook, Bishop, Queen). True if (p,q) lies on that
    // kind of line and every square in between is empty. The destination itself is NOT checked.
    bool straightPathClear(int p, int q, Board& b) const;      // along a row or column
    bool diagonalPathClear(int p, int q, Board& b) const;      // along a diagonal

public:

    // Constructor for Piece
    Piece(Team t, int r, int c) : team(t), row(r), col(c) {}

    virtual ~Piece() {}
    virtual bool valid_move(int p, int q , Board& b) const = 0;
    virtual bool pathClear(int p , int q , Board& b) const = 0;

    // Moves the piece to (p,q) if its own valid_move and pathClear allow it. The same for every
    // piece, so it is written once here; the two calls inside it are the polymorphic part.
    // Returns the moved piece, or nullptr if the move failed.
    Piece* movePiece(int p , int q , Board& b);
    
    // Getter Functions for Board Class 

    virtual Role getRole() const = 0;
    Team getTeam() const { return team; }
    int getRow() const { return row;}
    int getColumn() const { return col; }
    bool hasMoved() const { return moveCount > 0; }     // castling needs a king and rook that never moved
};