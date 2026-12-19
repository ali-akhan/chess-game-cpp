#pragma once
#include <vector>
#include <utility>
#include "Types.hpp"
#include "Board.hpp"
#include "Piece.hpp"

// Where the game stands for the side that is about to move.
enum class GameState {
    Playing,      // normal position
    Check,        // side to move is in check but has at least one legal move
    Checkmate,    // side to move is in check and has NO legal move  -> the other side wins
    Stalemate     // side to move is NOT in check and has NO legal move -> draw
};

class Game {
private:
    Board board;
    Team turn;                       // side whose move it is
    bool check;                      // true if the side to move is currently in check
    GameState state;                 // Playing / Check / Checkmate / Stalemate for the side to move
    std::vector<Piece*> captured;    // pieces taken off the board (Game owns them)

    // En passant: the square a pawn jumped over with a double step on the PREVIOUS move,
    // or (-1,-1) if the previous move was anything else.
    int enPassantRow;
    int enPassantCol;

    // Everything needed to take one move back again.
    struct PlayedMove {
        Piece* mover = nullptr;
        int fromRow = 0, fromCol = 0;
        Piece* victim = nullptr;     // captured piece (nullptr if none)
        Piece* rook = nullptr;       // castling only: the rook that moved too
        int rookFromCol = 0;         // castling only: the column that rook came from
    };

    bool findKing(Team t, int& r, int& c) const;

    // Moves 'p' to (r,c) on the board without checking any rule. The target must be empty.
    void relocate(Piece* p, int r, int c);

    // ---- SPECIAL MOVES: they depend on what happened earlier in the game, so Game (not the
    //      piece, which only sees the board) decides whether they are allowed ----

    // Is king (fr,fc)->(tr,tc) an allowed castling move? Neither king nor rook has moved, the
    // squares between them are empty, and the king is not in check and does not pass through an
    // attacked square. (playIfLegal tests the square it lands on.)
    bool isCastling(int fr, int fc, int tr, int tc);

    // Is pawn (fr,fc)->(tr,tc) an en passant capture?
    bool isEnPassant(int fr, int fc, int tr, int tc) const;

    // ---- STEP 1: the shared "play it, test our own king, undo if needed" routine ----

    // Plays (fr,fc)->(tr,tc) on the real board and keeps it ONLY if it is legal, i.e.
    //   - it is castling, en passant, or allowed by the piece's own rules, and
    //   - the mover's own king is not attacked afterwards.
    // On success the move STAYS on the board and 'move' describes it, including the captured
    // piece. On failure the board is exactly as before and false is returned.
    // It does NOT look at whose turn it is - callers decide that.
    bool playIfLegal(int fr, int fc, int tr, int tc, PlayedMove& move);

    // Reverses a move that playIfLegal() left on the board.
    void undoMove(const PlayedMove& move);

    // "Would this move be legal?" - plays it with playIfLegal() and always undoes it, so
    // the board is untouched afterwards.
    bool isLegalMove(int fr, int fc, int tr, int tc);

    // ---- STEP 2 / 3 helpers ----

    // Does 't' have at least one legal move? (tries every piece against all 64 squares)
    bool hasLegalMove(Team t);

    // Recomputes 'check' and 'state' for the side to move (called after every real move).
    void updateState();

    // ---- PROMOTION ----

    // Replaces the pawn standing on (r,c) with a new Queen / Rook / Bishop / Knight of the same
    // team. Only called when a move is committed, never during trial moves, so there is nothing
    // to undo.
    void promotePawn(int r, int c, Role role);

public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    // Tries to move the piece on (fr,fc) to (tr,tc) for the side whose turn it is.
    // Returns false (and changes nothing) if the move is illegal, including a move
    // that leaves the mover's own king in check, or if the game is already over.
    // After a successful move the turn passes and the game state is re-evaluated
    // (check / checkmate / stalemate).
    //
    // 'promotion' is the piece a pawn becomes when this move takes it to the last row
    // (Queen, Rook, Bishop or Knight; default Queen). It is ignored for every other move.
    // A promoting move with any other role (Pawn, King) is rejected.
    bool makeMove(int fr, int fc, int tr, int tc, Role promotion = Role::Queen);

    // Would moving the piece on (fr,fc) to row 'tr' be a pawn promotion? (a pawn reaching the
    // far row). Lets a UI ask the player which piece they want before sending the move.
    bool isPromotionMove(int fr, int fc, int tr) const;

    // Is the king of 'victim' attacked by any piece of the other team?
    // Scans every enemy piece, so discovered checks are caught too.
    bool isInCheck(Team victim);

    // STEP 4: every square the piece on (r,c) can legally move to, as (row, col) pairs.
    // Empty if there is no piece there, it is not that side's turn, or the game is over.
    // Meant for highlighting moves in the UI; does not change the board.
    std::vector<std::pair<int,int>> legalMoves(int r, int c);

    const Board& getBoard() const { return board; }    // read-only view, e.g. for drawing the position
    const std::vector<Piece*>& getCaptured() const { return captured; }   // pieces taken so far, in order
    bool sideToMoveInCheck() const { return check; }
    GameState getState() const { return state; }
    bool isGameOver() const { return state == GameState::Checkmate || state == GameState::Stalemate; }
    Team getTurn() const { return turn; }
};
