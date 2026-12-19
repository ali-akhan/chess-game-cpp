cmake_minimum_required(VERSION 3.10)
project(ChessEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(chess
    backend/src/main.cpp
    backend/src/Board.cpp
    backend/src/Game.cpp
    backend/src/Piece.cpp
    backend/src/Rook.cpp
    backend/src/Knight.cpp
    backend/src/Bishop.cpp
    backend/src/Queen.cpp
    backend/src/King.cpp
    backend/src/Pawn.cpp
)

target_include_directories(chess PRIVATE backend/include backend/third_party)

# The server serves the HTML page from this folder (can be overridden on the command line).
target_compile_definitions(chess PRIVATE FRONTEND_DIR="${CMAKE_SOURCE_DIR}/frontend")

# cpp-httplib needs the socket library on Windows and threads elsewhere.
if(WIN32)
    target_compile_definitions(chess PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(chess PRIVATE ws2_32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(chess PRIVATE Threads::Threads)
endif()
