#include "Knight.hpp"
#include <iostream>
#include <cstdlib>


//-------------->   Valid Move Logic  <--------------//    
    bool Knight::valid_move(int p, int q, Board& b) const{
    bool status = false;
    // MAIN IF Statement (CHECK FOR EMPTY BOX)
    if(b.board[p][q] != nullptr){
        if ((*b.board[p][q]).getTeam()==this->getTeam()){
        return status;
    }
                                                        // Return false if Same 
                                                        // Team Piece on the block (p,q) 
    }                                                   
    else{                               
                                                    // Check Bounds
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

void Knight::movePiece( int p , int q , Board& b){
    if ((valid_move(p,q,b)) && (pathClear(p,q,b))){
    int i = this->row;
    int j = this->col;
    b.board[i][j]=nullptr;
    b.board[p][q]=this;            
    this->row=p;
    this->col=q;
    }
}

    //Destructor 
    Knight::~Knight(){std::cout <<"\nKnight Destroyed";}

    // Getter Functions for Board Class 
    Role Knight::getRole() const {
        return Role::Knight;
    }