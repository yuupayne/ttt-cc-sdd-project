#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include <array>
#include <cstddef>

enum class Mark {
    Empty,
    Circle,
    Cross,
};

enum class MoveResult {
    Accepted,
    OutOfBounds,
    Occupied,
    InvalidMark,
    GameFinished,
};

class GameBoard {
public:
    static constexpr std::size_t kBoardSize = 3;

    GameBoard();

    Mark markAt(std::size_t row, std::size_t column) const;
    MoveResult placeMark(std::size_t row, std::size_t column, Mark mark);
    void reset();

private:
    std::array<std::array<Mark, kBoardSize>, kBoardSize> cells_;
};

#endif
