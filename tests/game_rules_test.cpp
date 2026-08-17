#include "game_rules.h"

#include <array>
#include <cassert>
#include <initializer_list>

namespace {

struct Cell {
    std::size_t row;
    std::size_t column;
};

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

void playAcceptedMoves(GameRules& rules, std::initializer_list<Cell> moves) {
    for (const Cell move : moves) {
        assert(rules.placeMark(move.row, move.column) == MoveResult::Accepted);
    }
}

bool matchesWinningLine(const std::array<Cell, 3>& cells) {
    for (const WinningLine& winningLine : kWinningLines) {
        bool matches = true;
        for (const Cell winningCell : winningLine) {
            bool containsCell = false;
            for (const Cell cell : cells) {
                if (cell.row == winningCell.row && cell.column == winningCell.column) {
                    containsCell = true;
                }
            }
            if (!containsCell) {
                matches = false;
            }
        }
        if (matches) {
            return true;
        }
    }

    return false;
}

void assertInitialGameState(const GameRules& rules) {
    assert(rules.currentTurn() == Mark::Circle);
    assert(rules.gameResult() == GameResult::InProgress);

    for (std::size_t row = 0; row < GameBoard::kBoardSize; ++row) {
        for (std::size_t column = 0; column < GameBoard::kBoardSize; ++column) {
            assert(rules.board().markAt(row, column) == Mark::Empty);
        }
    }
}

void testStartsWithCircleTurn() {
    const GameRules rules;

    assertInitialGameState(rules);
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

void testReportsEveryWinningLineForBothMarks() {
    for (const WinningLine& line : kWinningLines) {
        std::array<Cell, 6> otherCells{};
        std::size_t otherCellCount = 0;
        for (std::size_t row = 0; row < GameBoard::kBoardSize; ++row) {
            for (std::size_t column = 0; column < GameBoard::kBoardSize; ++column) {
                const Cell cell{row, column};
                bool belongsToWinningLine = false;
                for (const Cell lineCell : line) {
                    if (cell.row == lineCell.row && cell.column == lineCell.column) {
                        belongsToWinningLine = true;
                    }
                }
                if (!belongsToWinningLine && otherCellCount < otherCells.size()) {
                    otherCells[otherCellCount++] = cell;
                }
            }
        }

        GameRules circleRules;
        playAcceptedMoves(circleRules, {
            line[0], otherCells[0], line[1], otherCells[1], line[2],
        });
        assert(circleRules.gameResult() == GameResult::CircleWon);

        std::array<Cell, 3> crossOtherCells{};
        bool foundNonWinningCells = false;
        for (std::size_t first = 0; first < otherCellCount && !foundNonWinningCells; ++first) {
            for (std::size_t second = first + 1; second < otherCellCount && !foundNonWinningCells; ++second) {
                for (std::size_t third = second + 1; third < otherCellCount; ++third) {
                    const std::array<Cell, 3> candidate{{
                        otherCells[first], otherCells[second], otherCells[third],
                    }};
                    if (!matchesWinningLine(candidate)) {
                        crossOtherCells = candidate;
                        foundNonWinningCells = true;
                        break;
                    }
                }
            }
        }
        assert(foundNonWinningCells);

        GameRules crossRules;
        playAcceptedMoves(crossRules, {
            crossOtherCells[0], line[0], crossOtherCells[1], line[1],
            crossOtherCells[2], line[2],
        });
        assert(crossRules.gameResult() == GameResult::CrossWon);
    }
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

void assertRejectsFinishedMoveWithoutChangingState(
    GameRules& rules,
    std::size_t row,
    std::size_t column) {
    const Mark turnBeforeMove = rules.currentTurn();
    const Mark markBeforeMove = rules.board().markAt(row, column);

    assert(rules.placeMark(row, column) == MoveResult::GameFinished);
    assert(rules.currentTurn() == turnBeforeMove);
    assert(rules.board().markAt(row, column) == markBeforeMove);
}

void testRejectsMovesAfterCircleWin() {
    GameRules rules;
    playAcceptedMoves(rules, {{0, 0}, {1, 0}, {0, 1}, {1, 1}, {0, 2}});

    assert(rules.gameResult() == GameResult::CircleWon);
    assert(rules.currentTurn() == Mark::Circle);
    assertRejectsFinishedMoveWithoutChangingState(rules, 2, 2);
}

void testRejectsMovesAfterCrossWin() {
    GameRules rules;
    playAcceptedMoves(rules, {{0, 0}, {0, 1}, {1, 0}, {1, 1}, {2, 2}, {2, 1}});

    assert(rules.gameResult() == GameResult::CrossWon);
    assert(rules.currentTurn() == Mark::Cross);
    assertRejectsFinishedMoveWithoutChangingState(rules, 2, 0);
}

void testRejectsMovesAfterDraw() {
    GameRules rules;
    playAcceptedMoves(rules, {
        {0, 0}, {0, 1}, {0, 2},
        {1, 1}, {1, 0}, {1, 2},
        {2, 1}, {2, 0}, {2, 2},
    });

    assert(rules.gameResult() == GameResult::Draw);
    assert(rules.currentTurn() == Mark::Circle);
    assertRejectsFinishedMoveWithoutChangingState(rules, 0, 0);
}

void testRestartsAfterWin() {
    GameRules rules;
    playAcceptedMoves(rules, {{0, 0}, {1, 0}, {0, 1}, {1, 1}, {0, 2}});
    assert(rules.gameResult() == GameResult::CircleWon);

    rules.restart();

    assertInitialGameState(rules);
}

void testRestartsAfterDraw() {
    GameRules rules;
    playAcceptedMoves(rules, {
        {0, 0}, {0, 1}, {0, 2},
        {1, 1}, {1, 0}, {1, 2},
        {2, 1}, {2, 0}, {2, 2},
    });
    assert(rules.gameResult() == GameResult::Draw);

    rules.restart();

    assertInitialGameState(rules);
}

}  // namespace

int main() {
    testStartsWithCircleTurn();
    testAlternatesTurnsAfterAcceptedMoves();
    testKeepsTurnAfterRejectedOutOfBoundsMove();
    testKeepsTurnAfterRejectedOccupiedMove();
    testReportsInProgressBeforeBoardIsFullOrWon();
    testReportsEveryWinningLineForBothMarks();
    testReportsDrawForFullBoardWithoutWinner();
    testRejectsMovesAfterCircleWin();
    testRejectsMovesAfterCrossWin();
    testRejectsMovesAfterDraw();
    testRestartsAfterWin();
    testRestartsAfterDraw();
}
