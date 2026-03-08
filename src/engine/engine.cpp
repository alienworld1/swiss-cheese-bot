#include "../../include/engine/engine.h"
#include "../../include/board/global.h"
#include "../../include/board/utils.h"

void generatePawnMoves(const Board::State::GameState &state,
                       Move::MoveList &moveList, Bitboard::Square square,
                       Board::State::Side side) {
  int direction = (side == Board::State::Side::White) ? 8 : -8;
  Bitboard::Bitboard enemyPieces = (side == Board::State::Side::White)
                                       ? state.blackPieces
                                       : state.whitePieces;

  // check one square forward
  Bitboard::Square forwardSquare = square + direction;
  if (forwardSquare >= 0 && forwardSquare < 64 &&
      !Bitboard::getBit(state.occupiedSquares, forwardSquare)) {
    moveList.moves[moveList.count++] = Move::encodeMove(square, forwardSquare);
  }

  // check two squares forward from starting position
  int startingRankMin = (side == Board::State::Side::White) ? 8 : 48;
  int startingRankMax = (side == Board::State::Side::White) ? 16 : 56;
  if (square >= startingRankMin && square < startingRankMax) {
    Bitboard::Square doubleForwardSquare = square + 2 * direction;
    if (doubleForwardSquare >= 0 && doubleForwardSquare < 64 &&
        !Bitboard::getBit(state.occupiedSquares, forwardSquare) &&
        !Bitboard::getBit(state.occupiedSquares, doubleForwardSquare)) {
      moveList.moves[moveList.count++] =
          Move::encodeMove(square, doubleForwardSquare, 0, false, true);
    }
  }

  // check captures
  // left capture
  if (square % 8 != 0) {
    int offset = (side == Board::State::Side::White) ? 7 : -9;
    Bitboard::Square captureSquare = square + offset;
    if (captureSquare >= 0 && captureSquare < 64 &&
        Bitboard::getBit(enemyPieces, captureSquare)) {
      moveList.moves[moveList.count++] =
          Move::encodeMove(square, captureSquare, 0, true);
    }
  }

  // right capture
  if (square % 8 != 7) {
    int offset = (side == Board::State::Side::White) ? 9 : -7;
    Bitboard::Square captureSquare = square + offset;
    if (captureSquare >= 0 && captureSquare < 64 &&
        Bitboard::getBit(enemyPieces, captureSquare)) {
      moveList.moves[moveList.count++] =
          Move::encodeMove(square, captureSquare, 0, true);
    }
  }

  // en passant
  if (state.enPassantSquare != -1) {
    int enPassantRankMin = (side == Board::State::Side::White) ? 24 : 16;
    int enPassantRankMax = (side == Board::State::Side::White) ? 32 : 24;
    if (state.enPassantSquare >= enPassantRankMin &&
        state.enPassantSquare < enPassantRankMax) {
      // left en passant
      if (square % 8 != 0) {
        int offset = (side == Board::State::Side::White) ? 7 : -9;
        if (state.enPassantSquare == square + offset) {
          moveList.addMove(Move::encodeMove(square, state.enPassantSquare, 0,
                                            true, false, true));
        }
      }
      // right en passant
      if (square % 8 != 7) {
        int offset = (side == Board::State::Side::White) ? 9 : -7;
        if (state.enPassantSquare == square + offset) {
          moveList.addMove(Move::encodeMove(square, state.enPassantSquare, 0,
                                            true, false, true));
        }
      }
    }
  }
}

void generateKingMoves(const Board::State::GameState &state,
                       Move::MoveList &moveList, Bitboard::Square square,
                       Board::State::Side side) {

  // for now, as im not checking for checks
  [[maybe_unused]] Bitboard::Bitboard enemyPieces =
      (side == Board::State::Side::White) ? state.blackPieces
                                          : state.whitePieces;
  // check castling rights
  if (side == Board::State::Side::White) {
    if (state.castlingRights &
        static_cast<std::uint8_t>(
            Board::State::CastlingRights::WhiteKingside)) {
      // check if squares between king and rook are empty
      // for now, i'll leave out the check conditions and just verify the
      // squares are empty
      if (!Bitboard::getBit(state.occupiedSquares, 5) &&
          !Bitboard::getBit(state.occupiedSquares, 6)) {
        moveList.addMove(
            Move::encodeMove(square, 6, 0, false, false, false, true));
      }
    } else if (state.castlingRights &
               static_cast<std::uint8_t>(
                   Board::State::CastlingRights::WhiteQueenside)) {
      if (!Bitboard::getBit(state.occupiedSquares, 1) &&
          !Bitboard::getBit(state.occupiedSquares, 2) &&
          !Bitboard::getBit(state.occupiedSquares, 3)) {
        moveList.addMove(
            Move::encodeMove(square, 2, 0, false, false, false, true));
      }
    }
  } else {
    if (state.castlingRights &
        static_cast<std::uint8_t>(
            Board::State::CastlingRights::BlackKingside)) {
      if (!Bitboard::getBit(state.occupiedSquares, 61) &&
          !Bitboard::getBit(state.occupiedSquares, 62)) {
        moveList.addMove(
            Move::encodeMove(square, 62, 0, false, false, false, true));
      }
    } else if (state.castlingRights &
               static_cast<std::uint8_t>(
                   Board::State::CastlingRights::BlackQueenside)) {
      if (!Bitboard::getBit(state.occupiedSquares, 57) &&
          !Bitboard::getBit(state.occupiedSquares, 58) &&
          !Bitboard::getBit(state.occupiedSquares, 59)) {
        moveList.addMove(
            Move::encodeMove(square, 58, 0, false, false, false, true));
      }
    }
  }

  // now the other king moves
  Bitboard::Bitboard kingAttacks =
      Board::GlobalMasks::kingAttacks[square] & ~state.occupiedSquares;
  while (kingAttacks) {
    // get the lsb index
    Bitboard::Square targetSquare{Board::getLSBIndex(kingAttacks)};
    moveList.addMove(Move::encodeMove(square, targetSquare, 0, false));
    // pop the lsb
    kingAttacks &= kingAttacks - 1;
  }
}

void generateKnightMoves(const Board::State::GameState &state,
                         Move::MoveList &moveList, Bitboard::Square square,
                         Board::State::Side side) {
  Bitboard::Bitboard enemyPieces = (side == Board::State::Side::White)
                                       ? state.blackPieces
                                       : state.whitePieces;
  Bitboard::Bitboard knightAttacks =
      Board::GlobalMasks::knightAttacks[square] & ~state.occupiedSquares;
  while (knightAttacks) {
    // get the lsb index
    Bitboard::Square targetSquare{Board::getLSBIndex(knightAttacks)};
    moveList.addMove(Move::encodeMove(
        square, targetSquare, 0, Bitboard::getBit(enemyPieces, targetSquare)));
    // pop the lsb
    knightAttacks &= knightAttacks - 1;
  }
}

void generateBishopMoves(const Board::State::GameState &state,
                         Move::MoveList &moveList, Bitboard::Square square,
                         Board::State::Side side) {
  Bitboard::Bitboard enemyPieces = (side == Board::State::Side::White)
                                       ? state.blackPieces
                                       : state.whitePieces;
  Bitboard::Bitboard bishopAttacks =
      Board::GlobalMasks::getBishopAttacks(square, state.occupiedSquares) &
      ~state.occupiedSquares;
  while (bishopAttacks) {
    // get the lsb index
    Bitboard::Square targetSquare{Board::getLSBIndex(bishopAttacks)};
    moveList.addMove(Move::encodeMove(
        square, targetSquare, 0, Bitboard::getBit(enemyPieces, targetSquare)));
    // pop the lsb
    bishopAttacks &= bishopAttacks - 1;
  }
}

void generateRookMoves(const Board::State::GameState &state,
                       Move::MoveList &moveList, Bitboard::Square square,
                       Board::State::Side side) {
  Bitboard::Bitboard enemyPieces = (side == Board::State::Side::White)
                                       ? state.blackPieces
                                       : state.whitePieces;
  Bitboard::Bitboard rookAttacks =
      Board::GlobalMasks::getRookAttacks(square, state.occupiedSquares) &
      ~state.occupiedSquares;
  while (rookAttacks) {
    // get the lsb index
    Bitboard::Square targetSquare{Board::getLSBIndex(rookAttacks)};
    moveList.addMove(Move::encodeMove(
        square, targetSquare, 0, Bitboard::getBit(enemyPieces, targetSquare)));
    // pop the lsb
    rookAttacks &= rookAttacks - 1;
  }
}

void generateQueenMoves(const Board::State::GameState &state,
                        Move::MoveList &moveList, Bitboard::Square square,
                        Board::State::Side side) {
  Bitboard::Bitboard enemyPieces = (side == Board::State::Side::White)
                                       ? state.blackPieces
                                       : state.whitePieces;
  Bitboard::Bitboard queenAttacks =
      (Board::GlobalMasks::getRookAttacks(square, state.occupiedSquares) |
       Board::GlobalMasks::getBishopAttacks(square, state.occupiedSquares)) &
      ~state.occupiedSquares;
  while (queenAttacks) {
    // get the lsb index
    Bitboard::Square targetSquare{Board::getLSBIndex(queenAttacks)};
    moveList.addMove(Move::encodeMove(
        square, targetSquare, 0, Bitboard::getBit(enemyPieces, targetSquare)));
    // pop the lsb
    queenAttacks &= queenAttacks - 1;
  }
}

void generateMovesForSide(const Board::State::GameState &state,
                          Move::MoveList &moveList, Board::State::Side side) {
  Bitboard::Bitboard pieces{(side == Board::State::Side::White)
                                ? state.whitePieces
                                : state.blackPieces};
  for (Bitboard::Square square = 0; square < 64; ++square) {
    if (Bitboard::getBit(pieces, square)) {
      // generate moves for the specified side

      if (Bitboard::getBit(
              state.pieceBitboards[static_cast<int>(Piece::WhitePawn)],
              square)) {
        generatePawnMoves(state, moveList, square, Board::State::Side::White);
      }

      else if (Bitboard::getBit(
                   state.pieceBitboards[static_cast<int>(Piece::WhiteKing)],
                   square)) {
        generateKingMoves(state, moveList, square, Board::State::Side::White);
      }

      // now handle other leapers/sliders
      else if (Bitboard::getBit(
                   state.pieceBitboards[static_cast<int>(Piece::WhiteKnight)],
                   square)) {
        generateKnightMoves(state, moveList, square, Board::State::Side::White);
      }

      else if (Bitboard::getBit(
                   state.pieceBitboards[static_cast<int>(Piece::WhiteBishop)],
                   square)) {
        generateBishopMoves(state, moveList, square, Board::State::Side::White);
      }

      else if (Bitboard::getBit(
                   state.pieceBitboards[static_cast<int>(Piece::WhiteRook)],
                   square)) {
        generateRookMoves(state, moveList, square, Board::State::Side::White);
      }

      else if (Bitboard::getBit(
                   state.pieceBitboards[static_cast<int>(Piece::WhiteQueen)],
                   square)) {
        generateQueenMoves(state, moveList, square, Board::State::Side::White);
      }
    }
  }
}

void Engine::generateMoves(const Board::State::GameState &state,
                           Move::MoveList &moveList) {

  if (state.sideToPlay == Board::State::Side::White) {
    generateMovesForSide(state, moveList, Board::State::Side::White);
  } else {
    generateMovesForSide(state, moveList, Board::State::Side::Black);
  }
}
