#include "console_ui.h"

#include <cassert>
#include <cstddef>
#include <sstream>
#include <string>

namespace {

void testParsesOneBasedMoveInput() {
    std::size_t row = 0;
    std::size_t column = 0;

    assert(ConsoleUi::parseMoveInput("1 3", row, column));
    assert(row == 0);
    assert(column == 2);
}

void testRejectsMalformedAndOutOfRangeMoveInput() {
    std::size_t row = 0;
    std::size_t column = 0;

    assert(!ConsoleUi::parseMoveInput("", row, column));
    assert(!ConsoleUi::parseMoveInput("1", row, column));
    assert(!ConsoleUi::parseMoveInput("1 2 extra", row, column));
    assert(!ConsoleUi::parseMoveInput("0 1", row, column));
    assert(!ConsoleUi::parseMoveInput("1 4", row, column));
}

void testDisplaysInvalidAndOccupiedMoveMessages() {
    std::istringstream input("invalid\n1 1\n1 1\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    const std::string text = output.str();
    assert(text.find("入力形式または範囲外です") != std::string::npos);
    assert(text.find("そのマスは使用済みです") != std::string::npos);
    assert(text.find("手番: 〇") != std::string::npos);
    assert(text.find("手番: ×") != std::string::npos);
}

void testDisplaysWinAndRestartsGame() {
    std::istringstream input(
        "1 1\n2 1\n1 2\n2 2\n1 3\ny\n"
        "1 1\n2 1\n1 2\n2 2\n1 3\nn\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    const std::string text = output.str();
    const std::size_t firstCircleTurn = text.find("手番: 〇");
    assert(text.find("結果: 〇 の勝ちです") != std::string::npos);
    assert(text.find("もう一度遊びますか (y/n): ") != std::string::npos);
    assert(firstCircleTurn != std::string::npos);
    assert(text.find("手番: 〇", firstCircleTurn + 1) != std::string::npos);
    assert(text.find("ゲームを終了します") != std::string::npos);
}

void testDisplaysCrossWinResult() {
    std::istringstream input(
        "1 1\n1 2\n2 1\n2 2\n3 3\n3 2\nn\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    assert(output.str().find("結果: × の勝ちです") != std::string::npos);
}

void testDisplaysDrawResult() {
    std::istringstream input(
        "1 1\n1 2\n1 3\n2 2\n2 1\n2 3\n3 2\n3 1\n3 3\nn\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    assert(output.str().find("結果: 引き分けです") != std::string::npos);
}

}  // namespace

int main() {
    testParsesOneBasedMoveInput();
    testRejectsMalformedAndOutOfRangeMoveInput();
    testDisplaysInvalidAndOccupiedMoveMessages();
    testDisplaysWinAndRestartsGame();
    testDisplaysCrossWinResult();
    testDisplaysDrawResult();
}
