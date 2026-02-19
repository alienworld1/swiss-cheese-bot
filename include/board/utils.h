#ifndef BOARD_UTILS_H
#define BOARD_UTILS_H

#include "bitboard.h"
#include "state.h"

namespace Board {
constexpr Bitboard::Bitboard maskPawnAttacks(State::Side side,
                                             Bitboard::Square square);
constexpr Bitboard::Bitboard maskKnightAttacks(Bitboard::Square square);
constexpr Bitboard::Bitboard maskKingAttacks(Bitboard::Square square);
} // namespace Board

#endif
// !BOARD_UTILS_H