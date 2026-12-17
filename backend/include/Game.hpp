#pragma once
#include <vector>
#include "Types.hpp"
#include "Board.hpp"
#include "Piece.hpp"

class Game {
private:
    Board board;
    Team turn;                       // side whose move it is
    bool check;                      // true if the side to move is currently in check
    std::vector<Piece*> captured;    // pieces taken off the board (Game owns them)

    bool findKing(Team t, int& r, int& c) const;

public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    // Tries to move the piece on (fr,fc) to (tr,tc) for the side whose turn it is.
    // Returns false (and changes nothing) if the move is illegal, including a move
    // that leaves the mover's own king in check (it is played, tested, then undone).
    // After a successful move, the turn passes and check is re-evaluated.
    bool makeMove(int fr, int fc, int tr, int tc);

    // Is the king of 'victim' attacked by any piece of the other team?
    // Scans every enemy piece, so discovered checks are caught too.
    bool isInCheck(Team victim);

    bool sideToMoveInCheck() const { return check; }
    Team getTurn() const { return turn; }
};
