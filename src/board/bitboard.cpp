#include "../../include/board/bitboard.h"

#include <iostream>

void Bitboard::printBitboard(Bitboard board) {
  for (int rank = 7; rank >= 0; --rank) {
    for (int file = 0; file < 8; ++file) {
      Square square = rank * 8 + file;
      std::cout << (getBit(board, square) ? "1 " : ". ");
    }
    std::cout << std::endl;
  }
}
