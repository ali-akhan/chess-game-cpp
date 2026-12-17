#include "Game.hpp"

Game::Game() : turn(Team::White), check(false), state(GameState::Playing) {
    board.setup();       // standard starting position, White to move
}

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

//-------------->   STEP 1: play / undo / test a move   <--------------//

bool Game::playIfLegal(int fr, int fc, int tr, int tc, Piece*& victim) {
    victim = nullptr;

    // Reject anything off the board, and a "move" onto the piece's own square.
    if (fr < 0 || fr > 7 || fc < 0 || fc > 7) return false;
    if (tr < 0 || tr > 7 || tc < 0 || tc > 7) return false;
    if (fr == tr && fc == tc) return false;

    Piece* mover = board.board[fr][fc];
    if (mover == nullptr) return false;

    // Remember what stands on the target BEFORE the move: movePiece overwrites that square,
    // so after the move this pointer is the only way to reach the captured piece (and to
    // put it back if we have to undo).
    Piece* target = board.board[tr][tc];

    // The piece applies its own movement rules. nullptr means it refused (bad shape,
    // blocked path, own piece on the target, king stepping onto an attacked square...).
    if (mover->movePiece(tr, tc, board) == nullptr) return false;

    // The move is now on the board and the captured piece is already off it, so it can no
    // longer attack anything. If the mover's own king is attacked in this position, the move
    // was illegal (it left the king in check, moved a pinned piece, or walked into check).
    if (isInCheck(mover->getTeam())) {
        undoMove(fr, fc, tr, tc, target);
        return false;
    }

    victim = target;            // legal: the move stays, hand the captured piece to the caller
    return true;
}

void Game::undoMove(int fr, int fc, int tr, int tc, Piece* victim) {
    Piece* mover = board.board[tr][tc];   // after a move, the mover stands on the target square
    board.board[fr][fc] = mover;          // put it back where it came from
    board.board[tr][tc] = victim;         // and restore the captured piece (nullptr if none)
    mover->row = fr;                      // Piece::row/col are protected; Game is a friend
    mover->col = fc;
}

bool Game::isLegalMove(int fr, int fc, int tr, int tc) {
    Piece* victim = nullptr;
    if (!playIfLegal(fr, fc, tr, tc, victim)) return false;   // board already restored
    undoMove(fr, fc, tr, tc, victim);                          // it was legal: take it back again
    return true;
}

//-------------->   STEP 2: does a side have any legal move?   <--------------//

bool Game::hasLegalMove(Team t) {
    for (int fr = 0; fr < 8; fr++) {
        for (int fc = 0; fc < 8; fc++) {
            Piece* p = board.board[fr][fc];
            if (p == nullptr || p->getTeam() != t) continue;

            // Try this piece against every square; one legal move is enough to answer "yes".
            for (int tr = 0; tr < 8; tr++)
                for (int tc = 0; tc < 8; tc++)
                    if (isLegalMove(fr, fc, tr, tc)) return true;
        }
    }
    return false;
}

//-------------->   STEP 3: check / checkmate / stalemate   <--------------//

void Game::updateState() {
    bool inCheck = isInCheck(turn);       // is the side to move attacked right now?
    bool canMove = hasLegalMove(turn);    // can it do anything about it (or move at all)?

    check = inCheck;
    if (!canMove)
        state = inCheck ? GameState::Checkmate : GameState::Stalemate;
    else
        state = inCheck ? GameState::Check : GameState::Playing;
}

bool Game::makeMove(int fr, int fc, int tr, int tc) {
    if (isGameOver()) return false;       // nothing may be played after mate or stalemate

    // Only the side to move may move, and only its own pieces.
    if (fr < 0 || fr > 7 || fc < 0 || fc > 7) return false;
    Piece* mover = board.board[fr][fc];
    if (mover == nullptr || mover->getTeam() != turn) return false;

    Piece* victim = nullptr;
    if (!playIfLegal(fr, fc, tr, tc, victim)) return false;

    if (victim != nullptr) captured.push_back(victim);   // Game now owns the captured piece

    turn = (turn == Team::White) ? Team::Black : Team::White;
    updateState();                        // check / checkmate / stalemate for the new side to move
    return true;
}

//-------------->   STEP 4: legal moves of one piece (for the UI)   <--------------//

std::vector<std::pair<int,int>> Game::legalMoves(int r, int c) {
    std::vector<std::pair<int,int>> moves;

    if (isGameOver()) return moves;
    if (r < 0 || r > 7 || c < 0 || c > 7) return moves;

    Piece* p = board.board[r][c];
    if (p == nullptr || p->getTeam() != turn) return moves;

    for (int tr = 0; tr < 8; tr++)
        for (int tc = 0; tc < 8; tc++)
            if (isLegalMove(r, c, tr, tc)) moves.push_back(std::make_pair(tr, tc));

    return moves;
}
