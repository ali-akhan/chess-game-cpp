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

//-------------->   Check Test   <--------------//

// Would this king be attacked if it stood on (p,q)?
// The king is temporarily moved on the board so that:
//   - its old square no longer blocks a sliding attacker behind it, and
//   - a piece it would capture on (p,q) (even a defended one) is gone, and the king
//     itself is the target, which every enemy piece accepts as a capture.
bool King::inCheck(int p, int q, Board& b) {
    Piece* captured = b.board[p][q];
    b.board[row][col] = nullptr;
    b.board[p][q] = this;

    bool attacked = false;
    for (int i = 0; i < 8 && !attacked; i++) {
        for (int j = 0; j < 8 && !attacked; j++) {
            Piece* s = b.board[i][j];
            if (s == nullptr || s->getTeam() == this->getTeam()) continue;
            if (s->valid_move(p, q, b) && s->pathClear(p, q, b)) attacked = true;
        }
    }

    b.board[p][q] = captured;          // put everything back exactly as it was
    b.board[row][col] = this;
    return attacked;
}

//-------------->   MovePiece   <--------------//

// Returns the moved piece, or nullptr if the move isn't valid, the path isn't clear,
// or the destination is attacked
Piece* King::movePiece( int p , int q , Board& b){
    Piece* result = nullptr;
    if ((valid_move(p,q,b)) && (pathClear(p,q,b)) && !(inCheck(p,q,b))){
        int i = this->row;
        int j = this->col;
        b.board[i][j]=nullptr;
        b.board[p][q]=this;
        this->row=p;
        this->col=q;
        move_count++;
        result = this;
    }
    return result;
}

//-------------->   Role Getter   <--------------//

Role King::getRole() const { return Role::King; }
