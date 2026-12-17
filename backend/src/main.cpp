// Chess server: wraps the Game engine in a small HTTP API and serves the HTML frontend.
//
//   GET  /api/state                      -> current position (see stateJson)
//   GET  /api/moves?row=R&col=C          -> {"moves":[[r,c],...]}  legal targets of that piece
//   POST /api/move?fr=&fc=&tr=&tc=[&promotion=Queen|Rook|Bishop|Knight]
//                                        -> {"ok":bool,"error":"...","state":{...}}
//   POST /api/new                        -> a fresh game (state)
//   anything else                        -> static files from the frontend folder
//
// Coordinates are the engine's: row 0 = White's back rank (rank 1), row 7 = Black's (rank 8),
// col 0 = file a ... col 7 = file h.
//
// Usage: chess [port] [frontend_dir]        (defaults: 8080 and the project's frontend folder)

#include "httplib.h"          // must come before the engine headers (Windows socket headers)

#include <cstdlib>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <sstream>

#include "Game.hpp"
#include "Board.hpp"
#include "Piece.hpp"

#ifndef FRONTEND_DIR
#define FRONTEND_DIR "frontend"
#endif

//-------------->   Names used in the JSON   <--------------//

static const char* teamName(Team t) { return t == Team::White ? "White" : "Black"; }

static const char* roleName(Role r) {
    switch (r) {
        case Role::Pawn:   return "Pawn";
        case Role::Knight: return "Knight";
        case Role::Bishop: return "Bishop";
        case Role::Rook:   return "Rook";
        case Role::Queen:  return "Queen";
        case Role::King:   return "King";
    }
    return "Pawn";
}

static const char* stateName(GameState s) {
    switch (s) {
        case GameState::Playing:   return "Playing";
        case GameState::Check:     return "Check";
        case GameState::Checkmate: return "Checkmate";
        case GameState::Stalemate: return "Stalemate";
    }
    return "Playing";
}

//-------------->   Server state (one game at a time)   <--------------//

struct LastMove { bool valid = false; int fr = 0, fc = 0, tr = 0, tc = 0; };

static std::mutex gameMutex;                       // httplib handles requests on several threads
static std::unique_ptr<Game> game(new Game());
static LastMove lastMove;

//-------------->   JSON building   <--------------//

static std::string pieceJson(const Piece* p) {
    if (p == nullptr) return "null";
    return std::string("{\"team\":\"") + teamName(p->getTeam()) + "\",\"role\":\"" + roleName(p->getRole()) + "\"}";
}

// Whole position as one JSON object:
//   board[row][col] -> null or {team, role};  turn;  state;  inCheck;  gameOver;
//   winner (only after checkmate);  captured[] in capture order;  lastMove [fr,fc,tr,tc] or null
// Caller must hold gameMutex.
static std::string stateJson() {
    std::ostringstream o;
    const Board& b = game->getBoard();

    o << "{\"board\":[";
    for (int r = 0; r < 8; r++) {
        o << (r ? "," : "") << "[";
        for (int c = 0; c < 8; c++) o << (c ? "," : "") << pieceJson(b.getPiece(r, c));
        o << "]";
    }
    o << "],\"turn\":\"" << teamName(game->getTurn()) << "\"";
    o << ",\"state\":\"" << stateName(game->getState()) << "\"";
    o << ",\"inCheck\":" << (game->sideToMoveInCheck() ? "true" : "false");
    o << ",\"gameOver\":" << (game->isGameOver() ? "true" : "false");

    if (game->getState() == GameState::Checkmate) {
        // The side to move is the one that has been mated, so the other side won.
        Team winner = (game->getTurn() == Team::White) ? Team::Black : Team::White;
        o << ",\"winner\":\"" << teamName(winner) << "\"";
    } else {
        o << ",\"winner\":null";
    }

    o << ",\"captured\":[";
    const std::vector<Piece*>& cap = game->getCaptured();
    for (size_t i = 0; i < cap.size(); i++) o << (i ? "," : "") << pieceJson(cap[i]);
    o << "]";

    if (lastMove.valid)
        o << ",\"lastMove\":[" << lastMove.fr << "," << lastMove.fc << "," << lastMove.tr << "," << lastMove.tc << "]";
    else
        o << ",\"lastMove\":null";

    o << "}";
    return o.str();
}

//-------------->   Request helpers   <--------------//

// A coordinate must be a single digit 0-7; anything else is rejected, never guessed at.
static bool coordParam(const httplib::Request& req, const char* name, int& out) {
    if (!req.has_param(name)) return false;
    std::string s = req.get_param_value(name);
    if (s.size() != 1 || s[0] < '0' || s[0] > '7') return false;
    out = s[0] - '0';
    return true;
}

static bool promotionParam(const httplib::Request& req, Role& out) {
    out = Role::Queen;                                    // default when not given
    if (!req.has_param("promotion")) return true;
    std::string s = req.get_param_value("promotion");
    if (s == "Queen")  { out = Role::Queen;  return true; }
    if (s == "Rook")   { out = Role::Rook;   return true; }
    if (s == "Bishop") { out = Role::Bishop; return true; }
    if (s == "Knight") { out = Role::Knight; return true; }
    return false;
}

// State-changing requests must come from our own page. Browsers attach an Origin header to
// cross-site POSTs, so a different website cannot make your browser play moves on this server.
static bool sameOrigin(const httplib::Request& req, int port) {
    if (!req.has_header("Origin")) return true;           // curl, scripts: no Origin header
    std::string o = req.get_header_value("Origin");
    return o == "http://127.0.0.1:" + std::to_string(port) || o == "http://localhost:" + std::to_string(port);
}

static void sendJson(httplib::Response& res, const std::string& body, int status = 200) {
    res.status = status;
    res.set_content(body, "application/json");
}

static void sendError(httplib::Response& res, int status, const char* message) {
    sendJson(res, std::string("{\"error\":\"") + message + "\"}", status);
}

//-------------->   Main   <--------------//

int main(int argc, char** argv) {
    int port = 8080;
    std::string frontendDir = FRONTEND_DIR;
    if (argc > 1) {
        port = std::atoi(argv[1]);
        if (port < 1 || port > 65535) { std::cerr << "Invalid port: " << argv[1] << "\n"; return 1; }
    }
    if (argc > 2) frontendDir = argv[2];

    httplib::Server svr;
    svr.set_default_headers({{"Cache-Control", "no-store"}});   // always serve the latest page while developing

    svr.set_exception_handler([](const httplib::Request&, httplib::Response& res, std::exception_ptr) {
        sendError(res, 500, "internal error");
    });

    // ---- GET /api/state ----
    svr.Get("/api/state", [](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(gameMutex);
        sendJson(res, stateJson());
    });

    // ---- GET /api/moves?row=&col= ----
    svr.Get("/api/moves", [](const httplib::Request& req, httplib::Response& res) {
        int r, c;
        if (!coordParam(req, "row", r) || !coordParam(req, "col", c)) { sendError(res, 400, "row and col must be 0-7"); return; }

        std::lock_guard<std::mutex> lock(gameMutex);
        std::ostringstream o;
        o << "{\"moves\":[";
        std::vector<std::pair<int,int>> moves = game->legalMoves(r, c);
        for (size_t i = 0; i < moves.size(); i++)
            o << (i ? "," : "") << "[" << moves[i].first << "," << moves[i].second << "]";
        o << "]}";
        sendJson(res, o.str());
    });

    // ---- POST /api/move?fr=&fc=&tr=&tc=[&promotion=] ----
    svr.Post("/api/move", [port](const httplib::Request& req, httplib::Response& res) {
        if (!sameOrigin(req, port)) { sendError(res, 403, "cross-origin request refused"); return; }

        int fr, fc, tr, tc;
        Role promotion;
        if (!coordParam(req, "fr", fr) || !coordParam(req, "fc", fc) ||
            !coordParam(req, "tr", tr) || !coordParam(req, "tc", tc)) { sendError(res, 400, "fr, fc, tr, tc must be 0-7"); return; }
        if (!promotionParam(req, promotion)) { sendError(res, 400, "promotion must be Queen, Rook, Bishop or Knight"); return; }

        std::lock_guard<std::mutex> lock(gameMutex);
        bool ok = game->makeMove(fr, fc, tr, tc, promotion);
        if (ok) lastMove = LastMove{true, fr, fc, tr, tc};

        std::string body = std::string("{\"ok\":") + (ok ? "true" : "false");
        if (!ok) body += ",\"error\":\"illegal move\"";
        body += ",\"state\":" + stateJson() + "}";
        sendJson(res, body);
    });

    // ---- POST /api/new ----
    svr.Post("/api/new", [port](const httplib::Request& req, httplib::Response& res) {
        if (!sameOrigin(req, port)) { sendError(res, 403, "cross-origin request refused"); return; }
        std::lock_guard<std::mutex> lock(gameMutex);
        game.reset(new Game());
        lastMove = LastMove();
        sendJson(res, stateJson());
    });

    // ---- the HTML page and its assets ----
    if (!svr.set_mount_point("/", frontendDir)) {
        std::cerr << "Warning: frontend folder not found: " << frontendDir << "\n";
    }

    // Loopback only: the game is reachable from this computer, not from the network.
    if (!svr.bind_to_port("127.0.0.1", port)) {
        std::cerr << "Could not listen on 127.0.0.1:" << port << " (is it already in use?)\n";
        return 1;
    }
    std::cout << "Chess server running at http://127.0.0.1:" << port << "/  (Ctrl+C to stop)\n"
              << "Serving frontend from: " << frontendDir << std::endl;
    svr.listen_after_bind();
    return 0;
}
