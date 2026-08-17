#include "game_rules.h"

namespace {

Mark otherPlayer(Mark mark) {
    return mark == Mark::Circle ? Mark::Cross : Mark::Circle;
}

}  // namespace

GameRules::GameRules()
    : currentTurn_(Mark::Circle) {}

Mark GameRules::currentTurn() const {
    return currentTurn_;
}

const GameBoard& GameRules::board() const {
    return board_;
}

MoveResult GameRules::placeMark(std::size_t row, std::size_t column) {
    const MoveResult result = board_.placeMark(row, column, currentTurn_);
    if (result == MoveResult::Accepted) {
        currentTurn_ = otherPlayer(currentTurn_);
    }

    return result;
}
