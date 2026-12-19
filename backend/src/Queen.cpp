#include "Queen.hpp"
#include <iostream>
#include <cstdlib>

// Virtual Override Definitions

//-------------->   Valid Move Logic   <--------------//

bool Queen::valid_move(int p , int q , Board& b) const{
    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        // MAIN IF Statement (CHECK FOR EMPTY BOX)
        if (b.board[p][q] != nullptr){
                if ((*b.board[p][q]).getTeam()==this->getTeam()){
                    return status;                                  // Return false if Same
                                                                    // Team Piece on the block (p,q)
                    }
            }
        // Rook Motion (exactly one of row / column changes)
        // OR Bishop Motion (equal distance in rows and columns, and not the same square)
        if((((p==row) && (q!=col)) ^ ((p!=row) && (q==col))) || ((std::abs(p-row) == std::abs(q-col)) && (p!=row))){
                status= true;
            }
    }
    return status;

}


//-------------->   Path Clearance  <--------------//

// A queen slides like a rook or like a bishop.
bool Queen::pathClear(int p , int q , Board& b) const {
    return straightPathClear(p, q, b) || diagonalPathClear(p, q, b);
}

//-------------->   Role Getter  <--------------//

Role Queen::getRole() const{
    return Role::Queen;
}

//-------------->   Queen Destructor  <--------------//

Queen::~Queen() {}
