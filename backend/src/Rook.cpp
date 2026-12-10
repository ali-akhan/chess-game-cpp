#include "Rook.hpp"
#include "Board.hpp"

// Virtual Override Definitions

//Valid Move Logic
bool Rook::valid_move(int p , int q , Board& b) const{
    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
              // Forward Motion        // Upward Motion
        if (((p==row) && (q!=col)) ^ ((p!=row) && (q==col))){
            // Checking Path Clearance
            int i = this->row;
            int j = this->col;
            if ((p>i)&&(j==q)){
                while (i<p){
                    if(b.board[i][j]!=nullptr){
                        return status;
                    }

                }
            
            }
        
        }

        
    }
    return status;
}


// Get Role Getter Definition

Role Rook::getRole() const{
    return Role::Rook;
}

// Rook Destructor Definition

Rook::~Rook() { std::cout << "Rook destroyed\n"; }