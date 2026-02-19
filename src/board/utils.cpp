#include "../../include/board/utils.h"

constexpr Bitboard::Bitboard Board::maskPawnAttacks(State::Side side,
                                                    Bitboard::Square square) {
  Bitboard::Bitboard attacks{0};
  int rank{square / 8};
  int file{square % 8};

  if (side == State::Side::White) {
    if (file > 0 && rank < 7) {
      attacks |= (1ULL << ((rank + 1) * 8 + (file - 1)));
    }
    if (file < 7 && rank < 7) {
      attacks |= (1ULL << ((rank + 1) * 8 + (file + 1)));
    }
  } else {
    if (file > 0 && rank > 0) {
      attacks |= (1ULL << ((rank - 1) * 8 + (file - 1)));
    }
    if (file < 7 && rank > 0) {
      attacks |= (1ULL << ((rank - 1) * 8 + (file + 1)));
    }
  }

  return attacks;
}

constexpr Bitboard::Bitboard Board::maskKnightAttacks(Bitboard::Square square) {
  Bitboard::Bitboard attacks{0};
  int rank{square / 8};
  int file{square % 8};

  const std::array<std::pair<int, int>, 8> knightMoves{
      {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}}};

  for (const auto &[dr, df] : knightMoves) {
    int newRank = rank + dr;
    int newFile = file + df;
    if (newRank >= 0 && newRank < 8 && newFile >= 0 && newFile < 8) {
      attacks |= (1ULL << (newRank * 8 + newFile));
    }
  }

  return attacks;
}

constexpr Bitboard::Bitboard Board::maskKingAttacks(Bitboard::Square square) {
  Bitboard::Bitboard attacks{0};
  int rank{square / 8};
  int file{square % 8};

  for (int dr = -1; dr <= 1; ++dr) {
    for (int df = -1; df <= 1; ++df) {
      if (dr == 0 && df == 0)
        continue;
      int newRank = rank + dr;
      int newFile = file + df;
      if (newRank >= 0 && newRank < 8 && newFile >= 0 && newFile < 8) {
        attacks |= (1ULL << (newRank * 8 + newFile));
      }
    }
  }

  return attacks;
}

void Board::initializeKingKnightPawnAttackMasks() {
  for (int square = 0; square < 64; ++square) {
    pawnAttacks[0][square] = maskPawnAttacks(State::Side::White, square);
    pawnAttacks[1][square] = maskPawnAttacks(State::Side::Black, square);
    knightAttacks[square] = maskKnightAttacks(square);
    kingAttacks[square] = maskKingAttacks(square);
  }
}
