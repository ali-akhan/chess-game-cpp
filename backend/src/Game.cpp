#include "Game.hpp"

Game::Game() : turn(Team::White), check(false) {}

Game::~Game() {
    for (Piece* p : captured) delete p;
    // pieces still on the board are deleted by ~Board()
}

bool Game::findKing(Team t, int& r, int& c) const {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* p = board.board[i][j];
            if (p != nullptr && p->getTeam() == t && p->getRole() == Role::King) {
                r = i;
                c = j;
                return true;
            }
        }
    }
    return false;
}

bool Game::isInCheck(Team victim) {
    int kr, kc;
    if (!findKing(victim, kr, kc)) return false;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* p = board.board[i][j];
            if (p == nullptr || p->getTeam() == victim) continue;
            if (p->valid_move(kr, kc, board) && p->pathClear(kr, kc, board)) return true;
        }
    }
    return false;
}

bool Game::makeMove(int fr, int fc, int tr, int tc) {
    if (fr < 0 || fr > 7 || fc < 0 || fc > 7) return false;
    if (tr < 0 || tr > 7 || tc < 0 || tc > 7) return false;

    if (fr == tr && fc == tc) return false;  // not a move

    Piece* mover = board.board[fr][fc];
    if (mover == nullptr || mover->getTeam() != turn) return false;

    Piece* victim = board.board[tr][tc];     // grab it before movePiece overwrites the square

    if (mover->movePiece(tr, tc, board) == nullptr) return false;   // nullptr = illegal, nothing moved

    // The move is on the board now (any captured piece is already off it, so it can't
    // attack anymore). If our own king is attacked, the move is illegal: undo it.
    if (isInCheck(mover->getTeam())) {
        board.board[fr][fc] = mover;
        board.board[tr][tc] = victim;        // nullptr if the target square was empty
        mover->row = fr;
        mover->col = fc;
        return false;
    }

    if (victim != nullptr) captured.push_back(victim);

    turn = (turn == Team::White) ? Team::Black : Team::White;
    check = isInCheck(turn);                 // does the side that just moved give check?
    return true;
}
