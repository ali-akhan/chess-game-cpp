#include "Knight.hpp"
#include <iostream>
#include <cstdlib>

//-------------->   Valid Move Logic  <--------------//

bool Knight::valid_move(int p , int q , Board& b) const{
    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        // MAIN IF Statement (CHECK FOR EMPTY BOX)
        if (b.board[p][q] != nullptr){
                if ((*b.board[p][q]).getTeam()==this->getTeam()){
                    return status;                                  // Return false if Same
                                                                    // Team Piece on the block (p,q)
                    }
            }
        // L Motion: 2 squares one way and 1 the other
        if(((std::abs(p-row) == 2) && (std::abs(q-col) == 1)) || ((std::abs(p-row) == 1) && (std::abs(q-col) == 2))){
                status= true;
            }
    }
    return status;

}

//-------------->   Path Clearance  <--------------//

// A knight jumps, so nothing can be in the way.
bool Knight::pathClear(int p , int q , Board& b) const {

    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){      // Only the bounds matter
        status = true;
    }
    return status;
}

//-------------->   Destructor  <--------------//

Knight::~Knight() {}

//-------------->   Role Getter  <--------------//

Role Knight::getRole() const {
    return Role::Knight;
}
