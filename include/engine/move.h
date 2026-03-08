#ifndef MOVE_H
#define MOVE_H

#include <array>

namespace Move {

namespace {

// https://lichess.org/@/Tobs40/blog/why-a-reachable-position-can-have-at-most-218-playable-moves/a5xdxeqs
// max number of moves in a position is 218, so this is safe
constexpr int maxMoveListSize{256};
} // namespace

// encode move data into a single integer as opposed to a struct
// 0 - 5: from square (6 bits)
// 6 - 11: to square (6 bits)
// 12 - 15: promoted piece (0 - 11) (4 bits)
// 16 - capture flag (1 bit)
// 17 - double pawn push flag (1 bit)
// 18 - en passant flag (1 bit)
// 19 - castling flag (1 bit)
using Move = int;

constexpr Move encodeMove(int fromSquare, int toSquare, int promotedPiece = 0,
                          bool isCapture = false, bool isDoublePawnPush = false,
                          bool isEnPassant = false, bool isCastling = false) {
  return (fromSquare & 0x3F) | ((toSquare & 0x3F) << 6) |
         ((promotedPiece & 0xF) << 12) | (isCapture << 16) |
         (isDoublePawnPush << 17) | (isEnPassant << 18) | (isCastling << 19);
}

constexpr int getFromSquare(Move move) { return move & 0x3F; }
constexpr int getToSquare(Move move) { return (move >> 6) & 0x3F; }
constexpr int getPromotedPiece(Move move) { return (move >> 12) & 0xF; }
constexpr bool isCapture(Move move) { return (move >> 16) & 1; }
constexpr bool isDoublePawnPush(Move move) { return (move >> 17) & 1; }
constexpr bool isEnPassant(Move move) { return (move >> 18) & 1; }
constexpr bool isCastling(Move move) { return (move >> 19) & 1; }

struct MoveList {
  std::array<Move, maxMoveListSize> moves;
  int count{0};

  void addMove(Move move) {
    if (count < maxMoveListSize) {
      moves[count++] = move;
    }
  }
};

} // namespace Move
#endif // !MOVE_H
