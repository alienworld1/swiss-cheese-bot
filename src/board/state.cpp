#include "../../include/board/state.h"

#include <cctype>
#include <iostream>

void Board::State::clearBoard(GameState &state) {
  for (auto &bitboard : state.pieceBitboards) {
    bitboard = 0;
  }
  state.whitePieces = 0;
  state.blackPieces = 0;
  state.occupiedSquares = 0;
  state.sideToPlay = Side::White;
  state.enPassantSquare = -1;
  state.castlingRights = 0;
}

// Assumes valid FEN - no error handling
void Board::State::parseFEN(std::string_view fen, GameState &state) {
  clearBoard(state);

  std::size_t position{56}; // Start from a8 - fen lists ranks from 8 to 1
  std::size_t fenIndex{0};

  for (; fenIndex < fen.size() && fen[fenIndex] != ' '; ++fenIndex) {
    char c = fen[fenIndex];
    if (c == '/') {
      position -= 16; // Move down one rank
    } else if (std::isdigit(c)) {
      position += c - '0'; // Skip empty squares
    } else {
      Piece piece;
      switch (c) {
      case 'P':
        piece = Piece::WhitePawn;
        break;
      case 'N':
        piece = Piece::WhiteKnight;
        break;
      case 'B':
        piece = Piece::WhiteBishop;
        break;
      case 'R':
        piece = Piece::WhiteRook;
        break;
      case 'Q':
        piece = Piece::WhiteQueen;
        break;
      case 'K':
        piece = Piece::WhiteKing;
        break;
      case 'p':
        piece = Piece::BlackPawn;
        break;
      case 'n':
        piece = Piece::BlackKnight;
        break;
      case 'b':
        piece = Piece::BlackBishop;
        break;
      case 'r':
        piece = Piece::BlackRook;
        break;
      case 'q':
        piece = Piece::BlackQueen;
        break;
      case 'k':
        piece = Piece::BlackKing;
        break;
      default:
        // invalid fen - not handling for now
        continue;
      }
      Bitboard::setBit(state.pieceBitboards[static_cast<int>(piece)], position);
      if (piece <= Piece::WhiteKing) {
        Bitboard::setBit(state.whitePieces, position);
      } else {
        Bitboard::setBit(state.blackPieces, position);
      }
      Bitboard::setBit(state.occupiedSquares, position);
      ++position;
    }
  }

  fenIndex++; // Skip space
  switch (fen[fenIndex]) {
  case 'w':
    state.sideToPlay = Side::White;
    break;
  case 'b':
    state.sideToPlay = Side::Black;
    break;
  }

  fenIndex += 2; // Skip space and move to castling rights

  for (; fenIndex < fen.size() && fen[fenIndex] != ' '; ++fenIndex) {
    char c = fen[fenIndex];
    switch (c) {
    case 'K':
      state.castlingRights |=
          static_cast<std::uint8_t>(CastlingRights::WhiteKingside);
      break;
    case 'Q':
      state.castlingRights |=
          static_cast<std::uint8_t>(CastlingRights::WhiteQueenside);
      break;
    case 'k':
      state.castlingRights |=
          static_cast<std::uint8_t>(CastlingRights::BlackKingside);
      break;
    case 'q':
      state.castlingRights |=
          static_cast<std::uint8_t>(CastlingRights::BlackQueenside);
      break;
    }
  }

  fenIndex++; // Skip space
  if (fenIndex < fen.size() && fen[fenIndex] != '-') {
    char file = fen[fenIndex];
    char rank = fen[fenIndex + 1];
    state.enPassantSquare = (rank - '1') * 8 + (file - 'a');
  }
}

void Board::State::printBoard(const GameState &state) {
  for (int rank = 7; rank >= 0; --rank) {
    for (int file = 0; file < 8; ++file) {
      Bitboard::Square square = rank * 8 + file;
      char pieceChar = '.';
      for (std::size_t i = 0; i < state.pieceBitboards.size(); ++i) {
        if (Bitboard::getBit(state.pieceBitboards[i], square)) {
          pieceChar = "PNBRQKpnbrqk"[i];
          break;
        }
      }
      std::cout << pieceChar << ' ';
    }
    std::cout << std::endl;
  }
}