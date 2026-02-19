#include "../include/board/bitboard.h"
#include "../include/board/state.h"
#include "../include/board/utils.h"

#include <iostream>

int main() {
  Board::State::GameState state{};
  Board::State::parseFEN(
      "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
      state);
  Board::State::printBoard(state);

  std::cout << "all pieces bitboard\n";
  Bitboard::printBitboard(state.occupiedSquares);

  return 0;
}
