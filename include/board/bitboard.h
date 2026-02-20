#ifndef BITBOARD_H
#define BITBOARD_H

#include <cstdint>

namespace Bitboard {
using Bitboard = uint64_t;
using Square = int;

constexpr inline bool getBit(Bitboard board, Square square) {
  return (board >> square) & 1ULL;
}

inline void setBit(Bitboard &board, Square square) {
  board |= (1ULL << square);
}

inline void clearBit(Bitboard &board, Square square) {
  board &= ~(1ULL << square);
}

constexpr inline int countBits(Bitboard board) {
  return __builtin_popcountll(board);
}

void printBitboard(Bitboard board);
} // namespace Bitboard

#endif // !BITBOARD_H
