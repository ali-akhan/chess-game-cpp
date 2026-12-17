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

public:

    // Constructor for Piece
    Piece(Team t, int r, int c) : team(t), row(r), col(c) {}

    virtual ~Piece() { std::cout << "Piece destroyed\n"; }
    virtual bool valid_move(int p, int q , Board& b) const = 0;
    virtual bool pathClear(int p , int q , Board& b) const = 0;
    virtual void movePiece(int p , int q , Board& b) = 0;
    
    // Getter Functions for Board Class 

    virtual Role getRole() const = 0;
    Team getTeam() const { return team; }
    int getRow() const { return row;}
    int getColumn() const { return col; }
};