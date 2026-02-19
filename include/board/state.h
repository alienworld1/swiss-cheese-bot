#ifndef BOARD_STATE_H
#define BOARD_STATE_H

#include "bitboard.h"
#include <array>
#include <cstdint>
#include <string_view>

enum class Piece {
  WhitePawn = 0,
  WhiteKnight,
  WhiteBishop,
  WhiteRook,
  WhiteQueen,
  WhiteKing,
  BlackPawn,
  BlackKnight,
  BlackBishop,
  BlackRook,
  BlackQueen,
  BlackKing,
};

namespace Board::State {
enum Side { White = 0, Black = 1 };

enum class CastlingRights {
  None = 0,
  WhiteKingside = 1 << 0,
  WhiteQueenside = 1 << 1,
  BlackKingside = 1 << 2,
  BlackQueenside = 1 << 3
};

struct GameState {
  std::array<Bitboard::Bitboard, 12>
      pieceBitboards{};                 // One bitboard per piece type
  Bitboard::Bitboard whitePieces{};     // All white pieces
  Bitboard::Bitboard blackPieces{};     // All black pieces
  Bitboard::Bitboard occupiedSquares{}; // All occupied squares

  Side sideToPlay{Side::White};

  // -1 if no en passant square
  Bitboard::Square enPassantSquare{-1};

  std::uint8_t castlingRights{0}; // Bitmask of CastlingRights
};

void parseFEN(std::string_view fen, GameState &state);
void printBoard(const GameState &state);
void clearBoard(GameState &state);

} // namespace Board::State

#endif // !BOARD_STATE_H
