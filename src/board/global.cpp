#include "../../include/board/global.h"
#include "../../include/board/bitboard.h"
#include "../../include/board/utils.h"

std::array<std::array<Bitboard::Bitboard, 64>, 2>
    Board::GlobalMasks::pawnAttacks{};
std::array<Bitboard::Bitboard, 64> Board::GlobalMasks::knightAttacks{};
std::array<Bitboard::Bitboard, 64> Board::GlobalMasks::kingAttacks{};

void Board::GlobalMasks::initializeKingKnightPawnAttackMasks() {
  for (int square = 0; square < 64; ++square) {
    pawnAttacks[0][square] = Board::maskPawnAttacks(State::Side::White, square);
    pawnAttacks[1][square] = Board::maskPawnAttacks(State::Side::Black, square);
    knightAttacks[square] = Board::maskKnightAttacks(square);
    kingAttacks[square] = Board::maskKingAttacks(square);
    // Initialize rook and bishop attack masks
  }
}