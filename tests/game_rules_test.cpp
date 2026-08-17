#include "game_rules.h"

#include <cassert>

namespace {

void testStartsWithCircleTurn() {
    const GameRules rules;

    assert(rules.currentTurn() == Mark::Circle);
}

void testAlternatesTurnsAfterAcceptedMoves() {
    GameRules rules;

    assert(rules.placeMark(0, 0) == MoveResult::Accepted);
    assert(rules.board().markAt(0, 0) == Mark::Circle);
    assert(rules.currentTurn() == Mark::Cross);

    assert(rules.placeMark(1, 1) == MoveResult::Accepted);
    assert(rules.board().markAt(1, 1) == Mark::Cross);
    assert(rules.currentTurn() == Mark::Circle);
}

void testKeepsTurnAfterRejectedOutOfBoundsMove() {
    GameRules rules;

    assert(rules.placeMark(GameBoard::kBoardSize, 0) == MoveResult::OutOfBounds);
    assert(rules.currentTurn() == Mark::Circle);
    assert(rules.board().markAt(0, 0) == Mark::Empty);
}

void testKeepsTurnAfterRejectedOccupiedMove() {
    GameRules rules;
    assert(rules.placeMark(0, 0) == MoveResult::Accepted);

    assert(rules.placeMark(0, 0) == MoveResult::Occupied);
    assert(rules.currentTurn() == Mark::Cross);
    assert(rules.board().markAt(0, 0) == Mark::Circle);
}

}  // namespace

int main() {
    testStartsWithCircleTurn();
    testAlternatesTurnsAfterAcceptedMoves();
    testKeepsTurnAfterRejectedOutOfBoundsMove();
    testKeepsTurnAfterRejectedOccupiedMove();
}
