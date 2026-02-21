#ifndef BOARD_UTILS_H
#define BOARD_UTILS_H

#include "bitboard.h"
#include "state.h"

namespace Board {
Bitboard::Bitboard maskPawnAttacks(State::Side side, Bitboard::Square square);
Bitboard::Bitboard maskKnightAttacks(Bitboard::Square square);
Bitboard::Bitboard maskKingAttacks(Bitboard::Square square);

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

} // namespace Board

#endif
// !BOARD_UTILS_H