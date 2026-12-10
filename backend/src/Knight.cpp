#include "Knight.hpp"
#include "Board.hpp"
#include <iostream>
#include <cstdlib>

// Virtual Override Definitions
    
    bool Knight::valid_move(int p, int q, Board& b) const{
        bool status = false;
    // MAIN IF Statement (CHECK FOR EMPTY BOX)
    if ((*b.board[p][q]).getTeam()==this->getTeam()){
        return status;                                  // Return false if Same 
                                                        // Team Piece on the block (p,q) 
    }                                                   
    else{                               
                                                        // Else Check Path Clearance and Bounds
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        int dr = std::abs(p - row);
        int dc = std::abs(q - col);
        if (((dr == 2)  && (dc == 1)) ^ ((dr== 1)  && (dc == 2))){
            status=true;
        }
    }
    return status;
    }
}

bool Knight::capture(int p , int q , Board& b)const{
     if((*b.board[p][q]).getTeam()!=this->getTeam()){
        b.board[p][q]=nullptr;
        return true;
    }
    else{
        return false;
    }
}
    //Destructor 
    Knight::~Knight(){std::cout <<"\nKnight Destroyed";}

    // Getter Functions for Board Class 
    Role Knight::getRole() const {
        return Role::Knight;
    }