#include "../include/board/bitboard.h"
#include <iostream>

int main() {
    Bitboard::Bitboard board{0};
    Bitboard::setBit(board, 28); // Set A1

    Bitboard::setBit(board, 63);
    Bitboard::setBit(board, 0);
    Bitboard::clearBit(board, 28);

    Bitboard::printBitboard(board);

    if (Bitboard::getBit(board, 63)) {
        std::cout << "H8 is set\n";
    } else {
        std::cout << "H8 is not set\n";
    }

    return 0;
}