#include "../include/board/bitboard.h"
#include "../include/board/utils.h"

#include <print>

int main() {
  Board::initializeKingKnightPawnAttackMasks();

  Bitboard::printBitboard(Board::pawnAttacks[Board::State::White][0]);
  std::println();

  Bitboard::printBitboard(Board::pawnAttacks[Board::State::White][7]);
  std::println();

  Bitboard::printBitboard(Board::knightAttacks[24]); // Knight on a4
  std::println();

  Bitboard::printBitboard(Board::kingAttacks[27]); // King on d4
  std::println();

  Bitboard::printBitboard(Board::kingAttacks[31]); // King on h4
  std::println();

  return 0;
}
