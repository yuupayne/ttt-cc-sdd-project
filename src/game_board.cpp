#include "game_board.h"

GameBoard::GameBoard() {
    reset();
}

Mark GameBoard::markAt(std::size_t row, std::size_t column) const {
    return cells_.at(row).at(column);
}

MoveResult GameBoard::placeMark(std::size_t row, std::size_t column, Mark mark) {
    if (row >= kBoardSize || column >= kBoardSize) {
        return MoveResult::OutOfBounds;
    }

    if (mark == Mark::Empty) {
        return MoveResult::InvalidMark;
    }

    Mark& cell = cells_[row][column];
    if (cell != Mark::Empty) {
        return MoveResult::Occupied;
    }

    cell = mark;
    return MoveResult::Accepted;
}

void GameBoard::reset() {
    for (auto& row : cells_) {
        row.fill(Mark::Empty);
    }
}
