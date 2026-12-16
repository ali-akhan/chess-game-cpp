#include "Bishop.hpp"
#include <iostream>

    // Virtual Override Definitions
    
    bool Bishop::valid_move(int p, int q,Board& b) const {
        bool status = false;
    // MAIN IF Statement (CHECK FOR EMPTY BOX)
    if ((*b.board[p][q]).getTeam()==this->getTeam()){
        return status;                                  // Return false if Same 
                                                        // Team Piece on the block (p,q) 
    }                                                   
    else{                               
                                                        // Else Check Path Clearance and Bounds
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
              // Forward Motion        // BACK Motion
        if ((p+q) == (row+col) ^ (p-q)==(row-col)){

                // Checking Path Clearance
                int i = this->row;
                int j = this->col;

                if ((p>i)&&(q>j)){                  // Down-Right
                    i++;
                    j++;
                    while ((i<p)&&(j<q)){
                        if(b.board[i][j]!=nullptr){
                            return status;
                        }
                        i++;
                        j++;
                    }
                    status = true;
                }
                else if ((p>i)&&(q<j)){             // Down-Left
                    i++;
                    j--;
                    while ((i<p)&&(j>q)){
                        if(b.board[i][j]!=nullptr){
                            return status;
                        }
                        i++;
                        j--;
                    }
                    status = true;
                }
                else if ((p<i)&&(q>j)){             // Up-Right
                    i--;
                    j++;
                    while ((i>p)&&(j<q)){
                        if(b.board[i][j]!=nullptr){
                            return status;
                        }
                        i--;
                        j++;
                    }
                    status = true;
                }
                else if ((p<i)&&(q<j)){             // Up-Left
                    i--;
                    j--;
                    while ((i>p)&&(j>q)){
                        if(b.board[i][j]!=nullptr){
                            return status;
                        }
                        i--;
                        j--;
                    }
                    status = true;
        
        }

    }
}
    return status;
    }
}

void Bishop::movePiece( int p , int q , Board& b){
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
    Bishop::~Bishop() {std::cout <<"\nBishop Destroyed";}

    // Getter Functions for Board Class 
    Role Bishop::getRole() const {
        return Role::Bishop;
    }