#include <iostream>
#include "Game.hpp"
#include "Board.hpp"
#include "Piece.hpp"

// Placeholder console driver (will be replaced by the server entry point).

static char symbol(const Piece* p) {
    char c = '.';
    if (p == nullptr) return c;
    switch (p->getRole()) {
        case Role::Pawn:   c = 'p'; break;
        case Role::Knight: c = 'n'; break;
        case Role::Bishop: c = 'b'; break;
        case Role::Rook:   c = 'r'; break;
        case Role::Queen:  c = 'q'; break;
        case Role::King:   c = 'k'; break;
    }
    if (p->getTeam() == Team::White) c = static_cast<char>(c - 'a' + 'A');   // White = upper case
    return c;
}

static void print(const Board& b) {
    for (int r = 7; r >= 0; r--) {
        std::cout << r << "  ";
        for (int c = 0; c < 8; c++) std::cout << symbol(b.getPiece(r, c)) << ' ';
        std::cout << '\n';
    }
    std::cout << "\n   0 1 2 3 4 5 6 7\n\n";
}

int main() {
    Game game;
    print(game.getBoard());

    // A short scripted game (row, col) -> (row, col), White starts
    int moves[][4] = {
        {1, 4, 3, 4},   // e2-e4
        {6, 4, 4, 4},   // e7-e5
        {0, 6, 2, 5},   // Ng1-f3
        {7, 1, 5, 2},   // Nb8-c6
        {0, 5, 3, 2},   // Bf1-c4
        {7, 6, 5, 5},   // Ng8-f6
    };
    for (auto& m : moves) {
        bool ok = game.makeMove(m[0], m[1], m[2], m[3]);
        std::cout << "move " << m[0] << m[1] << " -> " << m[2] << m[3] << (ok ? " ok" : " REJECTED") << '\n';
    }
    std::cout << '\n';
    print(game.getBoard());
    std::cout << (game.getTurn() == Team::White ? "White" : "Black") << " to move\n";
    return 0;
}
