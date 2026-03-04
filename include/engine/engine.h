#ifndef ENGINE_H
#define ENGINE_H

#include "../board/state.h"
#include "move.h"

namespace Engine {
void generateMoves(const Board::State::GameState &state,
                   Move::MoveList &moveList);
}

#endif // !ENGINE_H
