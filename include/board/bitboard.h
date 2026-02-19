#ifndef BITBOARD_H
#define BITBOARD_H

#include <cstdint>

namespace Bitboard {
  using Bitboard = uint64_t;
  using Square = int;

  constexpr inline bool getBit(Bitboard board, Square square) {
    return (board >> square) & 1ULL;
  }

  constexpr inline void setBit(Bitboard& board, Square square) {
    board |= (1ULL << square);
  }

  constexpr inline void clearBit(Bitboard& board, Square square) {
    board &= ~(1ULL << square);
  }

  void printBitboard(Bitboard board);
}

#endif // !BITBOARD_H
