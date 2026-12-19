#include "King.hpp"
#include <cstdlib>

//-------------->   Valid Move Logic   <--------------//

bool King::valid_move(int p , int q , Board& b) const{
    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        // MAIN IF Statement (CHECK FOR EMPTY BOX)
        if (b.board[p][q] != nullptr){
                if ((*b.board[p][q]).getTeam()==this->getTeam()){
                    return status;                                  // Return false if Same
                                                                    // Team Piece on the block (p,q)
                    }
            }
        // One Square Motion: at most 1 square in each direction, and not the same square
        if((std::abs(p-row) <= 1) && (std::abs(q-col) <= 1) && ((std::abs(p-row) + std::abs(q-col)) > 0)){
                status= true;
            }
    }
    return status;

}

//-------------->   Path Clearance  <--------------//

// A king moves a single square, so there is never anything in between.
bool King::pathClear(int p , int q , Board& b) const {

    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){      // Only the bounds matter
        status = true;
    }
    return status;
}

//-------------->   Role Getter   <--------------//

Role King::getRole() const { return Role::King; }
