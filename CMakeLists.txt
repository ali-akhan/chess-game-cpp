cmake_minimum_required(VERSION 3.10)
project(ChessEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(chess
    backend/src/main.cpp
    backend/src/Board.cpp
    backend/src/Game.cpp
    backend/src/Rook.cpp
    backend/src/Knight.cpp
    backend/src/Bishop.cpp
    backend/src/Queen.cpp
    backend/src/King.cpp
    backend/src/Pawn.cpp
)

target_include_directories(chess PRIVATE backend/include)
