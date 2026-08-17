#ifndef GAME_RULES_H
#define GAME_RULES_H

#include "game_board.h"

#include <cstddef>

class GameRules {
public:
    GameRules();

    Mark currentTurn() const;
    const GameBoard& board() const;
    MoveResult placeMark(std::size_t row, std::size_t column);

private:
    GameBoard board_;
    Mark currentTurn_;
};

#endif
