#include "console_ui.h"

#include <istream>
#include <sstream>
#include <ostream>

namespace {

const char* markText(Mark mark) {
    switch (mark) {
    case Mark::Circle:
        return "〇";
    case Mark::Cross:
        return "×";
    case Mark::Empty:
        return " ";
    }

    return " ";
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
            output_ << "行 列を1から3で入力してください (例: 1 2): ";

            std::string moveInput;
            if (!std::getline(input_, moveInput)) {
                return;
            }

            std::size_t row = 0;
            std::size_t column = 0;
            if (!parseMoveInput(moveInput, row, column)) {
                output_ << "入力形式または範囲外です。行と列を1から3の整数で入力してください。\n";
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
    long inputRow = 0;
    long inputColumn = 0;
    std::string extraInput;

    if (!(parser >> inputRow >> inputColumn) || parser >> extraInput) {
        return false;
    }

    if (inputRow < 1 || inputRow > static_cast<long>(GameBoard::kBoardSize) ||
        inputColumn < 1 || inputColumn > static_cast<long>(GameBoard::kBoardSize)) {
        return false;
    }

    row = static_cast<std::size_t>(inputRow - 1);
    column = static_cast<std::size_t>(inputColumn - 1);
    return true;
}

void ConsoleUi::displayBoard(const GameRules& rules) const {
    output_ << "\n盤面:\n";
    for (std::size_t row = 0; row < GameBoard::kBoardSize; ++row) {
        output_ << ' ';
        for (std::size_t column = 0; column < GameBoard::kBoardSize; ++column) {
            output_ << markText(rules.board().markAt(row, column));
            if (column + 1 < GameBoard::kBoardSize) {
                output_ << " | ";
            }
        }
        output_ << '\n';
        if (row + 1 < GameBoard::kBoardSize) {
            output_ << "---+---+---\n";
        }
    }
}

void ConsoleUi::displayResult(GameResult result) const {
    switch (result) {
    case GameResult::CircleWon:
        output_ << "結果: 〇 の勝ちです。\n";
        break;
    case GameResult::CrossWon:
        output_ << "結果: × の勝ちです。\n";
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
        output_ << "範囲外です。行と列を1から3で入力してください。\n";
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
