#ifndef GLOBAL_H
#define GLOBAL_H

#include "bitboard.h"
#include <array>

namespace Board::GlobalMasks {
// masks to preinitialize via utils
// don't want to compute these on the fly every time
extern std::array<std::array<Bitboard::Bitboard, 64>, 2> pawnAttacks;
extern std::array<Bitboard::Bitboard, 64> knightAttacks;
extern std::array<Bitboard::Bitboard, 64> kingAttacks;

// sliding attacks - these will be used for magic bitboards
extern std::array<std::array<Bitboard::Bitboard, 4096>, 12> rookAttacks;
extern std::array<std::array<Bitboard::Bitboard, 512>, 12> bishopAttacks;

void initializeKingKnightPawnAttackMasks();
void initializeMagicBitboards();

} // namespace Board::GlobalMasks

#endif // !GLOBAL_H