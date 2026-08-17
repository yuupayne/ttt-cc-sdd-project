#include "game_rules.h"

#include <cassert>
#include <initializer_list>

namespace {

struct Cell {
    std::size_t row;
    std::size_t column;
};

void playAcceptedMoves(GameRules& rules, std::initializer_list<Cell> moves) {
    for (const Cell move : moves) {
        assert(rules.placeMark(move.row, move.column) == MoveResult::Accepted);
    }
}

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

void testReportsInProgressBeforeBoardIsFullOrWon() {
    GameRules rules;

    assert(rules.gameResult() == GameResult::InProgress);
    assert(rules.placeMark(1, 1) == MoveResult::Accepted);
    assert(rules.gameResult() == GameResult::InProgress);
}

void testReportsCircleHorizontalWin() {
    GameRules rules;

    playAcceptedMoves(rules, {{0, 0}, {1, 0}, {0, 1}, {1, 1}, {0, 2}});

    assert(rules.gameResult() == GameResult::CircleWon);
}

void testReportsCrossVerticalWin() {
    GameRules rules;

    playAcceptedMoves(rules, {{0, 0}, {0, 1}, {1, 0}, {1, 1}, {2, 2}, {2, 1}});

    assert(rules.gameResult() == GameResult::CrossWon);
}

void testReportsDiagonalWins() {
    GameRules circleRules;
    playAcceptedMoves(circleRules, {{0, 0}, {0, 1}, {1, 1}, {0, 2}, {2, 2}});
    assert(circleRules.gameResult() == GameResult::CircleWon);

    GameRules crossRules;
    playAcceptedMoves(crossRules, {{0, 0}, {0, 2}, {0, 1}, {1, 1}, {2, 2}, {2, 0}});
    assert(crossRules.gameResult() == GameResult::CrossWon);
}

void testReportsDrawForFullBoardWithoutWinner() {
    GameRules rules;

    playAcceptedMoves(rules, {
        {0, 0}, {0, 1}, {0, 2},
        {1, 1}, {1, 0}, {1, 2},
        {2, 1}, {2, 0}, {2, 2},
    });

    assert(rules.gameResult() == GameResult::Draw);
}

}  // namespace

int main() {
    testStartsWithCircleTurn();
    testAlternatesTurnsAfterAcceptedMoves();
    testKeepsTurnAfterRejectedOutOfBoundsMove();
    testKeepsTurnAfterRejectedOccupiedMove();
    testReportsInProgressBeforeBoardIsFullOrWon();
    testReportsCircleHorizontalWin();
    testReportsCrossVerticalWin();
    testReportsDiagonalWins();
    testReportsDrawForFullBoardWithoutWinner();
}
