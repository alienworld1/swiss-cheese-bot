#include "../../include/board/global.h"
#include "../../include/board/bitboard.h"
#include "../../include/board/utils.h"
#include <cstdint>
#include <print>

// precomputed magic numbers
// taken from
// https://github.com/Matthies/RubiChess/blob/master/src/board.cpp#L687
const std::uint64_t bishopmagics[] = {
    0x1002004102008200, 0x1002004102008200, 0x4310002248214800,
    0x402010c110014208, 0xa000a06240114001, 0xa000a06240114001,
    0x402010c110014208, 0xa000a06240114001, 0x1002004102008200,
    0x1002004102008200, 0x1002004102008200, 0x1002004102008200,
    0x100c009840001000, 0x4310002248214800, 0xa000a06240114001,
    0x4310002248214800, 0x4310002248214800, 0x822143005020a148,
    0x0001901c00420040, 0x0880504024308060, 0x0100201004200002,
    0xa000a06240114001, 0x822143005020a148, 0x1002004102008200,
    0x1002004102008200, 0x1002004102008200, 0x1002004102008200,
    0x2008080100820102, 0x1481010004104010, 0x0002052000100024,
    0xc880221002060081, 0xc880221002060081, 0x4310002248214800,
    0xc880221002060081, 0x0001901c00420040, 0x8400208020080201,
    0x000e008400060020, 0x00449210e3902028, 0x402010c110014208,
    0xc880221002060081, 0x100c009840001000, 0xc880221002060081,
    0x1000820800c00060, 0x2803101084008800, 0x2200608200100080,
    0x0040900130840090, 0x0024010008800a00, 0x0400110410804810,
    0x402010c110014208, 0xa000a06240114001, 0xa000a06240114001,
    0x1002004102008200, 0x1002004102008200, 0x1002004102008200,
    0x1002004102008200, 0x1002004102008200, 0xa000a06240114001,
    0x4310002248214800, 0x1002004102008200, 0x1002004102008200,
    0x1002004102008200, 0x1002004102008200, 0x1002004102008200,
    0x1002004102008200};

const std::uint64_t rookmagics[] = {
    0x8200108041020020, 0x8200108041020020, 0xc880221002060081,
    0x0009100804021000, 0x0500010004107800, 0x0024010008800a00,
    0x0400110410804810, 0x8300038100004222, 0x004a800182c00020,
    0x0009100804021000, 0x3002200010c40021, 0x0020100104000208,
    0x01021001a0080020, 0x0884020010082100, 0x1000820800c00060,
    0x8020480110020020, 0x0002052000100024, 0x0200190040088100,
    0x0030802001a00800, 0x8010002004000202, 0x0040010100080010,
    0x2200608200100080, 0x0001901c00420040, 0x0001400a24008010,
    0x1400a22008001042, 0x8200108041020020, 0x2004500023002400,
    0x8105100028001048, 0x8010024d00014802, 0x8000820028030004,
    0x402010c110014208, 0x8300038100004222, 0x0001804002800124,
    0x0084022014041400, 0x0030802001a00800, 0x0110a01001080008,
    0x0b10080850081100, 0x000010040049020c, 0x0024010008800a00,
    0x014c800040100426, 0x1100400010208000, 0x0009100804021000,
    0x0010024871202002, 0x8014001028c80801, 0x1201082010a00200,
    0x0002008004102009, 0x8300038100004222, 0x0000401001a00408,
    0x4520920010210200, 0x0400110410804810, 0x8105100028001048,
    0x8105100028001048, 0x0802801009083002, 0x8200108041020020,
    0x8200108041020020, 0x4000a12400848110, 0x2000804026001102,
    0x2000804026001102, 0x800040a010040901, 0x80001802002c0422,
    0x0010b018200c0122, 0x200204802a080401, 0x8880604201100844,
    0x80000cc281092402};

constexpr int bishopRelevantBits{9};
constexpr int rookRelevantBits{12};

std::array<std::array<Bitboard::Bitboard, 64>, 2>
    Board::GlobalMasks::pawnAttacks{};
std::array<Bitboard::Bitboard, 64> Board::GlobalMasks::knightAttacks{};
std::array<Bitboard::Bitboard, 64> Board::GlobalMasks::kingAttacks{};
std::array<std::array<Bitboard::Bitboard, 4096>, 64>
    Board::GlobalMasks::rookAttacks{};
std::array<std::array<Bitboard::Bitboard, 512>, 64>
    Board::GlobalMasks::bishopAttacks{};

void Board::GlobalMasks::initializeKingKnightPawnAttackMasks() {
  for (int square = 0; square < 64; ++square) {
    pawnAttacks[0][square] = Board::maskPawnAttacks(State::Side::White, square);
    pawnAttacks[1][square] = Board::maskPawnAttacks(State::Side::Black, square);

    knightAttacks[square] = Board::maskKnightAttacks(square);
    kingAttacks[square] = Board::maskKingAttacks(square);
  }
}

void Board::GlobalMasks::initializeMagicBitboards() {
  for (Bitboard::Square square = 0; square < 64; ++square) {
    // rooks
    Bitboard::Bitboard rookMask{Board::maskRookAttacks(square)};
    int maskBits{Bitboard::countBits(rookMask)};
    int variations{1 << maskBits};
    for (int index = 0; index < variations; ++index) {
      Bitboard::Bitboard occupancy{
          Board::setOccupancy(index, maskBits, rookMask)};
      Bitboard::Bitboard rookAttack{
          Board::maskRookAttacksOnTheFly(square, occupancy)};
      int magicIndex{static_cast<int>((occupancy * rookmagics[square]) >>
                                      (64 - rookRelevantBits))};
      if (magicIndex >= 4096) {
        std::println(
            "Error: magic index out of bounds for rook on square {}: {}",
            square, magicIndex);
      }
      rookAttacks[square][magicIndex] = rookAttack;
    }

    // bishops
    Bitboard::Bitboard bishopMask{Board::maskBishopAttacks(square)};
    maskBits = Bitboard::countBits(bishopMask);
    variations = 1 << maskBits;
    for (int index = 0; index < variations; ++index) {
      Bitboard::Bitboard occupancy{
          Board::setOccupancy(index, maskBits, bishopMask)};
      Bitboard::Bitboard bishopAttack{
          Board::maskBishopAttacksOnTheFly(square, occupancy)};
      int magicIndex{static_cast<int>((occupancy * bishopmagics[square]) >>
                                      (64 - bishopRelevantBits))};
      bishopAttacks[square][magicIndex] = bishopAttack;
    }
  }
}

Bitboard::Bitboard
Board::GlobalMasks::getRookAttacks(Bitboard::Square square,
                                   Bitboard::Bitboard occupancy) {

  occupancy &= Board::maskRookAttacks(square);
  occupancy *= rookmagics[square];
  occupancy >>= (64 - rookRelevantBits);
  return rookAttacks[square][occupancy];
}

Bitboard::Bitboard
Board::GlobalMasks::getBishopAttacks(Bitboard::Square square,
                                     Bitboard::Bitboard occupancy) {
  occupancy &= Board::maskBishopAttacks(square);
  occupancy *= bishopmagics[square];
  occupancy >>= (64 - bishopRelevantBits);
  return bishopAttacks[square][occupancy];
}