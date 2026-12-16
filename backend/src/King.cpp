#include "King.hpp"
#include <cstdlib>



bool King::valid_move(int p, int q , Board& b) const {
    bool status = false;
    if (p < 0 || p > 7 || q < 0 || q > 7) return status;
    // MAIN IF Statement (CHECK FOR EMPTY BOX)
    if(b.board[p][q] != nullptr){
        if ((*b.board[p][q]).getTeam()==this->getTeam()){
        return status;                                  // Return false if Same                                                   // Team Piece on the block (p,q) 
    }
    }

    else{
    int dr = std::abs(p - row);
    int dc = std::abs(q - col);
        if((dr <= 1 && dc <= 1) && (dr + dc > 0)){
            status = true;
            }
    }
    return status;
}

bool King::inCheck ( int p , int q ,Board& b) const {
    for (int i =0; i<8 ; i++){
        for (int j = 0 ; j < 8 ; j++){
            if(b.board[i][j]!=nullptr){
                if (b.board[i][j]->getTeam()!=this->getTeam()){
                    if(b.board[i][j]->valid_move ( p , q , b) && pathClear ( p , q , b)){ return true;}
                }
            }
            
        }
    }
    return false;
}

void King::movePiece(int p , int q , Board&b){
    if (valid_move( p , q , b) && !(inCheck( p , q , b))){
        int i = this->row;
        int j = this->col;
        b.board[i][j]=nullptr;
        b.board[p][q]=this;            
        this->row=p;
        this->col=q;
        move_count++;
    }
}

Role King::getRole() const { return Role::King; }