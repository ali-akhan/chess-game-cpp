#include "Bishop.hpp"
#include <iostream>
#include <cstdlib>

// Virtual Override Definitions

//-------------->   Valid Move Logic   <--------------//

bool Bishop::valid_move(int p , int q , Board& b) const{
    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        // MAIN IF Statement (CHECK FOR EMPTY BOX)
        if (b.board[p][q] != nullptr){
                if ((*b.board[p][q]).getTeam()==this->getTeam()){
                    return status;                                  // Return false if Same
                                                                    // Team Piece on the block (p,q)
                    }
            }
        // Diagonal Motion: equal distance in rows and columns, and not the same square
        if((std::abs(p-row) == std::abs(q-col)) && (p!=row)){
                status= true;
            }
    }
    return status;

}


//-------------->   Path Clearance  <--------------//

// A bishop only slides along diagonals.
bool Bishop::pathClear(int p , int q , Board& b) const {
    return diagonalPathClear(p, q, b);
}

//-------------->   Role Getter  <--------------//

Role Bishop::getRole() const{
    return Role::Bishop;
}

//-------------->   Bishop Destructor  <--------------//

Bishop::~Bishop() {}
