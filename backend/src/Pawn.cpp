#include "Pawn.hpp"
#include <cstdlib>

// Virtual Override Definitions

//-------------->   Valid Move Logic   <--------------//

bool Pawn::valid_move(int p , int q , Board& b) const{
    bool status = false;
    if ((p<8 && q<8) && ((p>=0) && (q>=0))){
        // MAIN IF Statement (CHECK FOR EMPTY BOX)
        if (b.board[p][q] != nullptr){
                if ((*b.board[p][q]).getTeam()==this->getTeam()){
                    return status;                                  // Return false if Same
                                                                    // Team Piece on the block (p,q)
                    }
            }

        int dir = (this->getTeam() == Team::White) ? 1 : -1;        // White moves up the rows, Black down
        int startRow = (this->getTeam() == Team::White) ? 1 : 6;

        int forward = (p - row) * dir;                              // positive means toward the enemy side
        int dc = std::abs(q - col);

        // Single Step: straight ahead, onto an empty square
        // Double Step: straight ahead from the start row, onto an empty square
        // Capture: one square diagonally ahead, onto an enemy piece
        if((dc == 0 && forward == 1 && b.board[p][q] == nullptr) ||
           (dc == 0 && forward == 2 && row == startRow && b.board[p][q] == nullptr) ||
           (dc == 1 && forward == 1 && b.board[p][q] != nullptr)){
                status= true;
            }
    }
    return status;

}


//-------------->   MovePiece   <--------------//

// Returns the moved piece, or nullptr if the move isn't valid or the path isn't clear
Piece* Pawn::movePiece( int p , int q , Board& b){
    Piece* result = nullptr;
    if ((valid_move(p,q,b)) && (pathClear(p,q,b))){
        int i = this->row;
        int j = this->col;
        b.board[i][j]=nullptr;
        b.board[p][q]=this;
        this->row=p;
        this->col=q;
        result = this;
    }
    return result;
}


//-------------->   Path Clearance  <--------------//

bool Pawn::pathClear(int p , int q , Board& b) const {

    bool status = false;
    if (!((p<8 && q<8) && ((p>=0) && (q>=0)))) return status;    // Out of Bounds
    // Pawn path clearance (destination p,q is NOT checked here)

    status = true;
    if ((std::abs(p - row) == 2) && (q == col)){                 // Double Step: the square in between must be empty
        if (b.board[(p + row) / 2][col] != nullptr) status = false;
    }
    return status;
}

//-------------->   Role Getter  <--------------//

Role Pawn::getRole() const{
    return Role::Pawn;
}
