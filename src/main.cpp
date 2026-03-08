#include "../include/board/global.h"
#include "../include/board/state.h"
#include "../include/engine/engine.h"

#include <chrono>
#include <print>

/*
Bitboard map
8 | 56 57 58 59 60 61 62 63
7 | 48 49 50 51 52 53 54 55
6 | 40 41 42 43 44 45 46 47
5 | 32 33 34 35 36 37 38 39
4 | 24 25 26 27 28 29 30 31
3 | 16 17 18 19 20 21 22 23
2 |  8  9 10 11 12 13 14 15
1 |  0  1  2  3  4  5  6  7
    -----------------------
     a  b  c  d  e  f  g  h
*/

int main() {
  Board::GlobalMasks::initializeKingKnightPawnAttackMasks();
  Board::GlobalMasks::initializeMagicBitboards();

  // starting position fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq
  // - 0 1"

  Board::State::GameState state{};
  Board::State::parseFEN(
      "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", state);
  Board::State::printBoard(state);

  Move::MoveList moveList{};
  Engine::generateMoves(state, moveList);

  // 20 moves in the starting position
  std::println("Generated {} moves", moveList.count);
  std::println();

  // now the tricky position
  Board::State::parseFEN(
      "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
      state);
  Board::State::printBoard(state);

  moveList.count = 0;
  Engine::generateMoves(state, moveList);
  std::println("Generated {} moves", moveList.count);
  return 0;
}
