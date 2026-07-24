#include "game_board.h"

GameBoard::GameBoard() {
    reset();
}

Mark GameBoard::markAt(std::size_t row, std::size_t column) const {
    return cells_.at(row).at(column);
}

void GameBoard::reset() {
    for (auto& row : cells_) {
        row.fill(Mark::Empty);
    }
}
