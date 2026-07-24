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

void testPlacesMarkInEmptyCell() {
    GameBoard board;

    const MoveResult result = board.placeMark(1, 2, Mark::Circle);

    assert(result == MoveResult::Accepted);
    assert(board.markAt(1, 2) == Mark::Circle);
}

void testRejectsPlacementInOccupiedCellWithoutChangingBoard() {
    GameBoard board;
    assert(board.placeMark(0, 1, Mark::Circle) == MoveResult::Accepted);

    const MoveResult result = board.placeMark(0, 1, Mark::Cross);

    assert(result == MoveResult::Occupied);
    assert(board.markAt(0, 1) == Mark::Circle);
}

void testRejectsOutOfBoundsPlacementWithoutChangingBoard() {
    GameBoard board;

    const MoveResult result = board.placeMark(GameBoard::kBoardSize, 0, Mark::Cross);

    assert(result == MoveResult::OutOfBounds);
    assertAllCellsAreEmpty(board);
}

void testRejectsEmptyMarkWithoutChangingBoard() {
    GameBoard board;

    const MoveResult result = board.placeMark(1, 1, Mark::Empty);

    assert(result == MoveResult::InvalidMark);
    assertAllCellsAreEmpty(board);
}

}  // namespace

int main() {
    GameBoard board;
    assertAllCellsAreEmpty(board);

    board.reset();
    assertAllCellsAreEmpty(board);

    testPlacesMarkInEmptyCell();
    testRejectsPlacementInOccupiedCellWithoutChangingBoard();
    testRejectsOutOfBoundsPlacementWithoutChangingBoard();
    testRejectsEmptyMarkWithoutChangingBoard();
}
