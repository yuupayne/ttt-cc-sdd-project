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

void testInitializesAllCellsAsEmpty() {
    GameBoard board;

    assertAllCellsAreEmpty(board);
}

void testPlacesCircleAndCrossInEmptyCells() {
    GameBoard board;

    const MoveResult circleResult = board.placeMark(1, 2, Mark::Circle);
    const MoveResult crossResult = board.placeMark(2, 0, Mark::Cross);

    assert(circleResult == MoveResult::Accepted);
    assert(crossResult == MoveResult::Accepted);
    assert(board.markAt(1, 2) == Mark::Circle);
    assert(board.markAt(2, 0) == Mark::Cross);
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

void testResetClearsAllPlacedMarks() {
    GameBoard board;
    assert(board.placeMark(0, 0, Mark::Circle) == MoveResult::Accepted);
    assert(board.placeMark(2, 2, Mark::Cross) == MoveResult::Accepted);

    board.reset();

    assertAllCellsAreEmpty(board);
}

}  // namespace

int main() {
    testInitializesAllCellsAsEmpty();
    testPlacesCircleAndCrossInEmptyCells();
    testRejectsPlacementInOccupiedCellWithoutChangingBoard();
    testRejectsOutOfBoundsPlacementWithoutChangingBoard();
    testRejectsEmptyMarkWithoutChangingBoard();
    testResetClearsAllPlacedMarks();
}
