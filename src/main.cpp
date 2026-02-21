#include "../include/board/bitboard.h"
#include "../include/board/global.h"
#include "../include/board/utils.h"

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

  Bitboard::Bitboard board{0};
  Bitboard::setBit(board, 0);  // a1
  Bitboard::setBit(board, 9);  // b2
  Bitboard::setBit(board, 18); // c3

  std::println("{}", Bitboard::countBits(board));
  std::println("{}", Bitboard::countBits(0xffff000000000000ULL));

  Bitboard::Bitboard board2{0};
  Bitboard::setBit(board2, 27); // d4
  Bitboard::setBit(board2, 28); // e4

  for (int i = 0; i < 4; ++i) {
    Bitboard::Bitboard occupancy{Board::setOccupancy(i, 2, board2)};
    Bitboard::printBitboard(occupancy);
    std::println();
  }

  return 0;
}
