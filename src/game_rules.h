#ifndef GAME_RULES_H
#define GAME_RULES_H

#include "game_board.h"

#include <cstddef>

enum class GameResult {
    InProgress,
    CircleWon,
    CrossWon,
    Draw,
};

class GameRules {
public:
    GameRules();

    Mark currentTurn() const;
    const GameBoard& board() const;
    GameResult gameResult() const;
    MoveResult placeMark(std::size_t row, std::size_t column);
    void restart();

private:
    GameBoard board_;
    Mark currentTurn_;
};

#endif
