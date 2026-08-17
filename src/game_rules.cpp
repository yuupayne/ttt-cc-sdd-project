#include "game_rules.h"

#include <array>

namespace {

using Cell = std::array<std::size_t, 2>;
using WinningLine = std::array<Cell, 3>;

constexpr std::array<WinningLine, 8> kWinningLines{{
    {{{0, 0}, {0, 1}, {0, 2}}},
    {{{1, 0}, {1, 1}, {1, 2}}},
    {{{2, 0}, {2, 1}, {2, 2}}},
    {{{0, 0}, {1, 0}, {2, 0}}},
    {{{0, 1}, {1, 1}, {2, 1}}},
    {{{0, 2}, {1, 2}, {2, 2}}},
    {{{0, 0}, {1, 1}, {2, 2}}},
    {{{0, 2}, {1, 1}, {2, 0}}},
}};

Mark otherPlayer(Mark mark) {
    return mark == Mark::Circle ? Mark::Cross : Mark::Circle;
}

bool hasWinningLine(const GameBoard& board, Mark mark) {
    for (const WinningLine& line : kWinningLines) {
        if (board.markAt(line[0][0], line[0][1]) == mark &&
            board.markAt(line[1][0], line[1][1]) == mark &&
            board.markAt(line[2][0], line[2][1]) == mark) {
            return true;
        }
    }

    return false;
}

bool isBoardFull(const GameBoard& board) {
    for (std::size_t row = 0; row < GameBoard::kBoardSize; ++row) {
        for (std::size_t column = 0; column < GameBoard::kBoardSize; ++column) {
            if (board.markAt(row, column) == Mark::Empty) {
                return false;
            }
        }
    }

    return true;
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

GameResult GameRules::gameResult() const {
    if (hasWinningLine(board_, Mark::Circle)) {
        return GameResult::CircleWon;
    }

    if (hasWinningLine(board_, Mark::Cross)) {
        return GameResult::CrossWon;
    }

    return isBoardFull(board_) ? GameResult::Draw : GameResult::InProgress;
}

MoveResult GameRules::placeMark(std::size_t row, std::size_t column) {
    if (gameResult() != GameResult::InProgress) {
        return MoveResult::GameFinished;
    }

    const MoveResult result = board_.placeMark(row, column, currentTurn_);
    if (result == MoveResult::Accepted && gameResult() == GameResult::InProgress) {
        currentTurn_ = otherPlayer(currentTurn_);
    }

    return result;
}

void GameRules::restart() {
    board_.reset();
    currentTurn_ = Mark::Circle;
}
