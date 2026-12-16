#include "Queen.hpp"
#include <iostream>


//-------------->   Valid Move Logic  <--------------//
    
    bool Queen::valid_move(int p, int q, Board& b) const{
        bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        // MAIN IF Statement (CHECK FOR EMPTY BOX)
        if (b.board[p][q] != nullptr){
                if ((*b.board[p][q]).getTeam()==this->getTeam()){
                    return status;                                  // Return false if Same 
                                                                    // Team Piece on the block (p,q) 
                    }
        }                                                   
        else{                                                                                 // Else Check Path Clearance and Bounds
        
                // (MOTION OF BISHOP)                   (XOR)                              (MOTION OF ROOK)
            if (((p+q)== (row+col) ^ (p-q)==(row-col)) ^ (((p==row) && (q!=col)) ^ ((p!=row) && (q==col)))){
                status=true;
                }
            }
    }
  return status;  
}

//-------------->   MovePiece  <--------------//

void Queen::movePiece( int p , int q , Board& b){
    if ((valid_move(p,q,b)) && (pathClear(p,q,b))){
    int i = this->row;
    int j = this->col;
    b.board[i][j]=nullptr;
    b.board[p][q]=this;            
    this->row=p;
    this->col=q;
    }
}

//-------------->   Path Clearance  <--------------//

bool Queen::pathClear(int p , int q , Board& b) const {

    bool status = false;
    // Checking Path Clearance
                int i = this->row;
                int j = this->col;

                if ((p>i)&&(q==j)){                 // Down
                    i++;
                    while (i<p){
                        if(b.board[i][j]!=nullptr){
                            return status;
                        }
                        i++;
                    }
                    status = true;
                }
                else if ((p<i)&&(q==j)){            // Up
                    i--;
                    while (i>p){
                        if(b.board[i][j]!=nullptr){
                            return status;
                        }
                        i--;
                    }
                    status = true;
                }
                else if ((q>j)&&(p==i)){            // Right
                    j++;
                    while (j<q){
                        if(b.board[i][j]!=nullptr){
                            return status;
                        }
                        j++;
                    }
                    status = true;
                }
                else if ((q<j)&&(p==i)){            // Left
                    j--;
                    while (j>q){
                        if(b.board[i][j]!=nullptr){
                            return status;
                        }
                        j--;
                    }
                    status = true;
                }
                else if ((p>i)&&(q>j)){             // Down-Right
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
    return status;       
    }
          
    
//-------------->   Destructor  <--------------//

    Queen::~Queen(){std::cout <<"\nQueen Destroyed";}

//-------------->   Role Getter  <--------------//
    Role Queen::getRole() const {
        return Role::Queen;
    }