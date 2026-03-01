#include "../include/board/global.h"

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

  // speed test
  auto start{std::chrono::steady_clock::now()};
  for (int i = 0; i < 1000000; ++i) {
    std::println("Iteration: {}", i);
    Board::GlobalMasks::getRookAttacks(36, 0x0000001001000000);
  }
  auto end{std::chrono::steady_clock::now()};
  auto duration{
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
          .count()};
  std::println(
      "Time taken for 1 million rook and bishop attack calculations: {} ms",
      duration);

  return 0;
}
