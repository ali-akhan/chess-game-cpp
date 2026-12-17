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


//-------------->   MovePiece   <--------------//

// Returns the moved piece, or nullptr if the move isn't valid or the path isn't clear
Piece* Rook::movePiece( int p , int q , Board& b){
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

bool Rook::pathClear(int p , int q , Board& b) const {

    bool status = false;
    if (!((p<8 && q<8) && ((p>=0) && (q>=0)))) return status;    // Out of Bounds
    // Rook path clearance (destination p,q is NOT checked here)

            int i = this->row;
            int j = this->col;

            if (p > i && q == j) {                       // Down
                for (int r = i + 1; r < p; r++)
                    if (b.board[r][j] != nullptr) return status;
                status = true;
            }
            else if (p < i && q == j) {                  // Up
                for (int r = i - 1; r > p; r--)
                    if (b.board[r][j] != nullptr) return status;
                status = true;
            }
            else if (q > j && p == i) {                  // Right
                for (int c = j + 1; c < q; c++)
                    if (b.board[i][c] != nullptr) return status;
                status = true;
            }
            else if (q < j && p == i) {                  // Left
                for (int c = j - 1; c > q; c--)
                    if (b.board[i][c] != nullptr) return status;
                status = true;
            }
        return status;  
    }

//-------------->   Role Getter  <--------------//

Role Rook::getRole() const{
    return Role::Rook;
}

//-------------->   Rook Destructor  <--------------//

Rook::~Rook() {}