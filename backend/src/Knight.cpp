#include "Knight.hpp"
#include <iostream>
#include <cstdlib>

// Virtual Override Definitions
    
    bool Knight::valid_move(int p, int q) const{
        bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        int dr = std::abs(p - row);
        int dc = std::abs(q - col);
        if (((dr == 2)  && (dc == 1)) ^ ((dr== 1)  && (dc == 2))){
            status=true;
        }
    }
    return status;
    }
    
    //Destructor 
    Knight::~Knight(){std::cout <<"\nKnight Destroyed";}

    // Getter Functions for Board Class 
    Role Knight::getRole() const {
        return Role::Knight;
    }