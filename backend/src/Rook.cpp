#include "Rook.hpp"
#include "Board.hpp"

// Virtual Override Definitions

//Valid Move Logic
bool Rook::valid_move(int p , int q , Board& b) const{
    bool status = false;
    
    // MAIN IF Statement (CHECK FOR EMPTY BOX)
    if ((*b.board[p][q]).getTeam()==this->getTeam()){
        return status;                                  // Return false if Same 
                                                        // Team Piece on the block (p,q) 
    }                                                   
    else{                               
                                                        // Else Check Path Clearance and Bounds
        if ((p<8 && q<8) && ((p>=0) && (q>=0))){
              // Forward Motion        // Upward Motion
        if (((p==row) && (q!=col)) ^ ((p!=row) && (q==col))){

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
    
    }
    return status;

    }
    
}

bool Rook::capture(int p , int q , Board& b)const {
    if((*b.board[p][q]).getTeam()!=this->getTeam()){
        return true;
    }
    else{
        return false;
    }
}

void Rook::movePiece( int p , int q , Board& b){
    if ((valid_move(p,q,b))){
    int i = this->row;
    int j = this->col;
    b.board[i][j]=nullptr;
    b.board[p][q]=this;            
    this->row=p;
    this->col=q;
    }
};

// Get Role Getter Definition

Role Rook::getRole() const{
    return Role::Rook;
}

// Rook Destructor Definition

Rook::~Rook() { std::cout << "Rook destroyed\n"; }