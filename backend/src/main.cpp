#include <iostream>
#include "Rook.hpp"

int main (){
    Piece* ptr = new Rook(Team::White, 0, 0);
    std::cout<<ptr->valid_move(5,2);
    delete ptr;
    return 0;
}