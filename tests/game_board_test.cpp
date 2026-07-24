#include "game_board.h"

#include <cassert>
#include <cstddef>

namespace {

void assertAllCellsAreEmpty(const GameBoard& board) {
    for (std::size_t row = 0; row < GameBoard::kBoardSize; ++row) {
        for (std::size_t column = 0; column < GameBoard::kBoardSize; ++column) {
            assert(board.markAt(row, column) == Mark::Empty);
        }
    }
}

}  // namespace

int main() {
    GameBoard board;
    assertAllCellsAreEmpty(board);

    board.reset();
    assertAllCellsAreEmpty(board);
}
