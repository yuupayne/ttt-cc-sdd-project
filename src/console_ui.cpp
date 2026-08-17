#include "console_ui.h"

#include <istream>
#include <sstream>
#include <ostream>

namespace {

const char* markText(Mark mark) {
    switch (mark) {
    case Mark::Circle:
        return "o";
    case Mark::Cross:
        return "x";
    case Mark::Empty:
        return " ";
    }

    return " ";
}

void displayMarkCell(std::ostream& output, Mark mark) {
    switch (mark) {
    case Mark::Empty:
        output << "   ";
        break;
    case Mark::Circle:
        output << " o ";
        break;
    case Mark::Cross:
        output << " x ";
        break;
    }
}

void displayNumberCell(std::ostream& output, std::size_t cellNumber) {
    output << ' ' << cellNumber << ' ';
}

}  // namespace

ConsoleUi::ConsoleUi(std::istream& input, std::ostream& output)
    : input_(input), output_(output) {}

void ConsoleUi::run() {
    GameRules rules;

    while (true) {
        while (rules.gameResult() == GameResult::InProgress) {
            displayBoard(rules);
            output_ << "手番: " << markText(rules.currentTurn()) << '\n';
            output_ << "マス番号を1から9で入力してください (例: 5): ";

            std::string moveInput;
            if (!std::getline(input_, moveInput)) {
                return;
            }

            std::size_t row = 0;
            std::size_t column = 0;
            if (!parseMoveInput(moveInput, row, column)) {
                output_ << "入力形式または範囲外です。マス番号を1から9の整数で入力してください。\n";
                continue;
            }

            const MoveResult result = rules.placeMark(row, column);
            if (result != MoveResult::Accepted) {
                displayMoveError(result);
            }
        }

        displayBoard(rules);
        displayResult(rules.gameResult());
        if (!askToRestart()) {
            output_ << "ゲームを終了します。\n";
            return;
        }

        rules.restart();
    }
}

bool ConsoleUi::parseMoveInput(
    const std::string& input,
    std::size_t& row,
    std::size_t& column) {
    std::istringstream parser(input);
    long inputCellNumber = 0;
    std::string extraInput;

    if (!(parser >> inputCellNumber) || parser >> extraInput) {
        return false;
    }

    const long maxCellNumber = static_cast<long>(
        GameBoard::kBoardSize * GameBoard::kBoardSize);
    if (inputCellNumber < 1 || inputCellNumber > maxCellNumber) {
        return false;
    }

    const std::size_t cellIndex = static_cast<std::size_t>(inputCellNumber - 1);
    row = cellIndex / GameBoard::kBoardSize;
    column = cellIndex % GameBoard::kBoardSize;
    return true;
}

void ConsoleUi::displayBoard(const GameRules& rules) const {
    output_ << "\n盤面:            マス番号\n";
    for (std::size_t row = 0; row < GameBoard::kBoardSize; ++row) {
        for (std::size_t column = 0; column < GameBoard::kBoardSize; ++column) {
            displayMarkCell(output_, rules.board().markAt(row, column));
            if (column + 1 < GameBoard::kBoardSize) {
                output_ << '|';
            }
        }
        output_ << "      ";
        for (std::size_t column = 0; column < GameBoard::kBoardSize; ++column) {
            displayNumberCell(
                output_,
                row * GameBoard::kBoardSize + column + 1);
            if (column + 1 < GameBoard::kBoardSize) {
                output_ << '|';
            }
        }
        output_ << '\n';
        if (row + 1 < GameBoard::kBoardSize) {
            output_ << "---+---+---      ---+---+---\n";
        }
    }
}

void ConsoleUi::displayResult(GameResult result) const {
    switch (result) {
    case GameResult::CircleWon:
        output_ << "結果: o の勝ちです。\n";
        break;
    case GameResult::CrossWon:
        output_ << "結果: x の勝ちです。\n";
        break;
    case GameResult::Draw:
        output_ << "結果: 引き分けです。\n";
        break;
    case GameResult::InProgress:
        break;
    }
}

void ConsoleUi::displayMoveError(MoveResult result) const {
    switch (result) {
    case MoveResult::OutOfBounds:
        output_ << "範囲外です。マス番号を1から9で入力してください。\n";
        break;
    case MoveResult::Occupied:
        output_ << "そのマスは使用済みです。別のマスを選んでください。\n";
        break;
    case MoveResult::InvalidMark:
        output_ << "無効な記号です。入力を確認してください。\n";
        break;
    case MoveResult::GameFinished:
        output_ << "ゲームは終了しています。再開始するか終了してください。\n";
        break;
    case MoveResult::Accepted:
        break;
    }
}

bool ConsoleUi::askToRestart() const {
    while (true) {
        output_ << "もう一度遊びますか (y/n): ";

        std::string restartInput;
        if (!std::getline(input_, restartInput)) {
            return false;
        }

        if (restartInput == "y" || restartInput == "Y") {
            return true;
        }
        if (restartInput == "n" || restartInput == "N") {
            return false;
        }

        output_ << "y または n を入力してください。\n";
    }
}
