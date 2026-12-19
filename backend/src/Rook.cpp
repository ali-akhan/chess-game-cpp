#include "Rook.hpp"

// Virtual Override Definitions

//-------------->   Valid Move Logic   <--------------//

bool Rook::valid_move(int p , int q , Board& b) const{
    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        // MAIN IF Statement (CHECK FOR EMPTY BOX)
        if (b.board[p][q] != nullptr){
                if ((*b.board[p][q]).getTeam()==this->getTeam()){
                    return status;                                  // Return false if Same 
                                                                    // Team Piece on the block (p,q) 
                    }
            }
        if(((p==row) && (q!=col)) ^ ((p!=row) && (q==col))){                                                                                        // Else Check Move is Valid as per piece
            // Forward Motion        // Upward Motion
                status= true;
            }                                                  
    }
    return status;

}


//-------------->   Path Clearance  <--------------//

// A rook only slides in straight lines.
bool Rook::pathClear(int p , int q , Board& b) const {
    return straightPathClear(p, q, b);
}

//-------------->   Role Getter  <--------------//

Role Rook::getRole() const{
    return Role::Rook;
}

//-------------->   Rook Destructor  <--------------//

Rook::~Rook() {}