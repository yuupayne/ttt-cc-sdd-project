#include "console_ui.h"

#include <cassert>
#include <cstddef>
#include <sstream>
#include <string>

namespace {

void testParsesNumberedMoveInput() {
    std::size_t row = 0;
    std::size_t column = 0;

    assert(ConsoleUi::parseMoveInput("1", row, column));
    assert(row == 0);
    assert(column == 0);

    assert(ConsoleUi::parseMoveInput("5", row, column));
    assert(row == 1);
    assert(column == 1);

    assert(ConsoleUi::parseMoveInput("9", row, column));
    assert(row == 2);
    assert(column == 2);
}

void testRejectsMalformedAndOutOfRangeMoveInput() {
    std::size_t row = 0;
    std::size_t column = 0;

    assert(!ConsoleUi::parseMoveInput("", row, column));
    assert(!ConsoleUi::parseMoveInput("1 2", row, column));
    assert(!ConsoleUi::parseMoveInput("1 extra", row, column));
    assert(!ConsoleUi::parseMoveInput("0", row, column));
    assert(!ConsoleUi::parseMoveInput("10", row, column));
}

void testDisplaysInvalidAndOccupiedMoveMessages() {
    std::istringstream input("invalid\n1\n1\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    const std::string text = output.str();
    assert(text.find("入力形式または範囲外です") != std::string::npos);
    assert(text.find("そのマスは使用済みです") != std::string::npos);
    assert(text.find("手番: o") != std::string::npos);
    assert(text.find("手番: x") != std::string::npos);
    assert(text.find("盤面:            マス番号") != std::string::npos);
    assert(text.find("   |   |          1 | 2 | 3 ") != std::string::npos);
    assert(text.find("---+---+---      ---+---+---") != std::string::npos);
    assert(text.find("   |   |          7 | 8 | 9 ") != std::string::npos);
    assert(text.find(" o |   |          1 | 2 | 3 ") != std::string::npos);
}

void testDisplaysWinAndRestartsGame() {
    std::istringstream input(
        "1\n4\n2\n5\n3\ny\n"
        "1\n4\n2\n5\n3\nn\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    const std::string text = output.str();
    const std::size_t firstCircleTurn = text.find("手番: o");
    assert(text.find("結果: o の勝ちです") != std::string::npos);
    assert(text.find("もう一度遊びますか (y/n): ") != std::string::npos);
    assert(firstCircleTurn != std::string::npos);
    assert(text.find("手番: o", firstCircleTurn + 1) != std::string::npos);
    assert(text.find("ゲームを終了します") != std::string::npos);
}

void testDisplaysCrossWinResult() {
    std::istringstream input(
        "1\n2\n4\n5\n9\n8\nn\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    assert(output.str().find("結果: x の勝ちです") != std::string::npos);
}

void testAlignsMixedMarkRowsWithReferenceBoard() {
    std::istringstream input("1\n4\n2\n5\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    assert(output.str().find(" x | x |          4 | 5 | 6 ") != std::string::npos);
}

void testDisplaysDrawResult() {
    std::istringstream input(
        "1\n2\n3\n5\n4\n6\n8\n7\n9\nn\n");
    std::ostringstream output;
    ConsoleUi ui(input, output);

    ui.run();

    assert(output.str().find("結果: 引き分けです") != std::string::npos);
}

}  // namespace

int main() {
    testParsesNumberedMoveInput();
    testRejectsMalformedAndOutOfRangeMoveInput();
    testDisplaysInvalidAndOccupiedMoveMessages();
    testDisplaysWinAndRestartsGame();
    testDisplaysCrossWinResult();
    testAlignsMixedMarkRowsWithReferenceBoard();
    testDisplaysDrawResult();
}
