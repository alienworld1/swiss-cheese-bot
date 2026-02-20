#include "../../include/board/utils.h"

#include <cmath>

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

Bitboard::Bitboard Board::maskRookAttacks(Bitboard::Square square) {
  Bitboard::Bitboard attacks{0};
  int rank{square / 8};
  int file{square % 8};

  // ignore the edge squares
  for (int r = 1; r < 7; ++r) {
    if (r != rank) {
      attacks |= (1ULL << (r * 8 + file));
    }
  }
  for (int f = 1; f < 7; ++f) {
    if (f != file) {
      attacks |= (1ULL << (rank * 8 + f));
    }
  }

  return attacks;
}

Bitboard::Bitboard Board::maskBishopAttacks(Bitboard::Square square) {
  Bitboard::Bitboard attacks{0};
  int rank{square / 8};
  int file{square % 8};

  // ignore the edge squares
  for (int r = 1; r < 7; ++r) {
    for (int f = 1; f < 7; ++f) {
      if (r != rank && f != file && std::abs(r - rank) == std::abs(f - file)) {
        attacks |= (1ULL << (r * 8 + f));
      }
    }
  }

  return attacks;
}

Bitboard::Bitboard Board::maskRookAttacksOnTheFly(Bitboard::Square square,
                                                  Bitboard::Bitboard blockers) {
  Bitboard::Bitboard attacks{0};
  int rank{square / 8};
  int file{square % 8};

  // up
  for (int r = rank + 1; r < 8; ++r) {
    attacks |= (1ULL << (r * 8 + file));
    if (blockers & (1ULL << (r * 8 + file))) {
      break;
    }
  }
  // down
  for (int r = rank - 1; r >= 0; --r) {
    attacks |= (1ULL << (r * 8 + file));
    if (blockers & (1ULL << (r * 8 + file))) {
      break;
    }
  }
  // right
  for (int f = file + 1; f < 8; ++f) {
    attacks |= (1ULL << (rank * 8 + f));
    if (blockers & (1ULL << (rank * 8 + f))) {
      break;
    }
  }
  // left
  for (int f = file - 1; f >= 0; --f) {
    attacks |= (1ULL << (rank * 8 + f));
    if (blockers & (1ULL << (rank * 8 + f))) {
      break;
    }
  }

  return attacks;
}

Bitboard::Bitboard
Board::maskBishopAttacksOnTheFly(Bitboard::Square square,
                                 Bitboard::Bitboard blockers) {
  Bitboard::Bitboard attacks{0};
  int rank{square / 8};
  int file{square % 8};

  // up-right
  for (int r = rank + 1, f = file + 1; r < 8 && f < 8; ++r, ++f) {
    attacks |= (1ULL << (r * 8 + f));
    if (blockers & (1ULL << (r * 8 + f))) {
      break;
    }
  }
  // up-left
  for (int r = rank + 1, f = file - 1; r < 8 && f >= 0; ++r, --f) {
    attacks |= (1ULL << (r * 8 + f));
    if (blockers & (1ULL << (r * 8 + f))) {
      break;
    }
  }
  // down-right
  for (int r = rank - 1, f = file + 1; r >= 0 && f < 8; --r, ++f) {
    attacks |= (1ULL << (r * 8 + f));
    if (blockers & (1ULL << (r * 8 + f))) {
      break;
    }
  }
  // down-left
  for (int r = rank - 1, f = file - 1; r >= 0 && f >= 0; --r, --f) {
    attacks |= (1ULL << (r * 8 + f));
    if (blockers & (1ULL << (r * 8 + f))) {
      break;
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
    // Initialize rook and bishop attack masks
  }
}

Bitboard::Bitboard Board::setOccupancy(int index, int bitsInMask,
                                       Bitboard::Bitboard attackMask) {
  Bitboard::Bitboard occupancy{0};

  for (int i = 0; i < bitsInMask; ++i) {
    int square = getLSBIndex(attackMask);
    Bitboard::clearBit(attackMask, square);

    if (index & (1 << i)) {
      occupancy |= (1ULL << square);
    }
  }

  return occupancy;
}