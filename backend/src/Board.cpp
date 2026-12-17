#include "Board.hpp"
#include "Piece.hpp"
#include "Rook.hpp"
#include "Knight.hpp"
#include "Bishop.hpp"
#include "Queen.hpp"
#include "King.hpp"
#include "Pawn.hpp"

//-------------->   Constructor / Destructor   <--------------//

Board::Board() {
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            board[i][j] = nullptr;
}

Board::~Board() {
    clear();
}

//-------------->   Clear   <--------------//

void Board::clear() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            delete board[i][j];
            board[i][j] = nullptr;
        }
    }
}

//-------------->   Setup   <--------------//

// White: back rank on row 0, pawns on row 1.  Black: back rank on row 7, pawns on row 6.
void Board::setup() {
    clear();

    for (int c = 0; c < 8; c++) {
        board[1][c] = new Pawn(Team::White, 1, c);
        board[6][c] = new Pawn(Team::Black, 6, c);
    }

    board[0][0] = new Rook  (Team::White, 0, 0);
    board[0][1] = new Knight(Team::White, 0, 1);
    board[0][2] = new Bishop(Team::White, 0, 2);
    board[0][3] = new Queen (Team::White, 0, 3);
    board[0][4] = new King  (Team::White, 0, 4);
    board[0][5] = new Bishop(Team::White, 0, 5);
    board[0][6] = new Knight(Team::White, 0, 6);
    board[0][7] = new Rook  (Team::White, 0, 7);

    board[7][0] = new Rook  (Team::Black, 7, 0);
    board[7][1] = new Knight(Team::Black, 7, 1);
    board[7][2] = new Bishop(Team::Black, 7, 2);
    board[7][3] = new Queen (Team::Black, 7, 3);
    board[7][4] = new King  (Team::Black, 7, 4);
    board[7][5] = new Bishop(Team::Black, 7, 5);
    board[7][6] = new Knight(Team::Black, 7, 6);
    board[7][7] = new Rook  (Team::Black, 7, 7);
}

//-------------->   Read Access   <--------------//

Piece* Board::getPiece(int r, int c) const {
    if (r < 0 || r > 7 || c < 0 || c > 7) return nullptr;
    return board[r][c];
}
