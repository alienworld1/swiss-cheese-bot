#ifndef BOARD_UTILS_H
#define BOARD_UTILS_H

#include "bitboard.h"
#include "state.h"

namespace Board {
constexpr Bitboard::Bitboard maskPawnAttacks(State::Side side,
                                             Bitboard::Square square);
constexpr Bitboard::Bitboard maskKnightAttacks(Bitboard::Square square);
constexpr Bitboard::Bitboard maskKingAttacks(Bitboard::Square square);

Bitboard::Bitboard maskRookAttacks(Bitboard::Square square);
Bitboard::Bitboard maskBishopAttacks(Bitboard::Square square);

Bitboard::Bitboard maskRookAttacksOnTheFly(Bitboard::Square square,
                                           Bitboard::Bitboard blockers);
Bitboard::Bitboard maskBishopAttacksOnTheFly(Bitboard::Square square,
                                             Bitboard::Bitboard blockers);

// magic bitboard related
namespace {
constexpr inline int getLSBIndex(Bitboard::Bitboard attackMask) {
  return __builtin_ctzll(attackMask);
}
} // namespace

Bitboard::Bitboard setOccupancy(int index, int bitsInMask,
                                Bitboard::Bitboard attackMask);
// masks to preinitialize via utils
// don't want to compute these on the fly every time
inline std::array<std::array<Bitboard::Bitboard, 64>, 2> pawnAttacks{};
inline std::array<Bitboard::Bitboard, 64> knightAttacks{};
inline std::array<Bitboard::Bitboard, 64> kingAttacks{};

void initializeKingKnightPawnAttackMasks();

} // namespace Board

#endif
// !BOARD_UTILS_H