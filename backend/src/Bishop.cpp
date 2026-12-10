#include "Bishop.hpp"
#include <iostream>

    // Virtual Override Definitions
    
    bool Bishop::valid_move(int p, int q,Board& b) const {
        bool status = false;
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
    
    //Destructor 
    Bishop::~Bishop() {std::cout <<"\nBishop Destroyed";}

    // Getter Functions for Board Class 
    Role Bishop::getRole() const {
        return Role::Bishop;
    }