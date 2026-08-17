#include "console_ui.h"
#include "game_rules.h"

#include <cassert>
#include <sstream>
#include <string>

namespace {

std::string runGame(const std::string& inputText) {
    std::istringstream input(inputText);
    std::ostringstream output;
    ConsoleUi ui(input, output);
    ui.run();
    return output.str();
}

std::size_t countOccurrences(const std::string& text, const std::string& needle) {
    std::size_t count = 0;
    std::size_t position = 0;
    while ((position = text.find(needle, position)) != std::string::npos) {
        ++count;
        position += needle.size();
    }

    return count;
}

void testCircleWinWithInputRejectionsAndRestart() {
    const std::string output = runGame(
        "abc\n4 1\n1 1\n1 1\n2 1\n1 2\n2 2\n1 3\ny\n"
        "1 1\n2 1\n1 2\n2 2\n1 3\nn\n");

    assert(output.find("入力形式または範囲外です") != std::string::npos);
    assert(output.find("そのマスは使用済みです") != std::string::npos);
    assert(countOccurrences(output, "結果: 〇 の勝ちです") == 2);
    assert(countOccurrences(output, "手番: 〇") >= 3);
    assert(output.find("ゲームを終了します") != std::string::npos);
}

void testCrossWin() {
    const std::string output = runGame(
        "1 1\n1 2\n2 1\n2 2\n3 3\n3 2\nn\n");

    assert(output.find("結果: × の勝ちです") != std::string::npos);
    assert(output.find("ゲームを終了します") != std::string::npos);
}

void testDrawWithRestart() {
    const std::string drawMoves =
        "1 1\n1 2\n1 3\n2 2\n2 1\n2 3\n3 2\n3 1\n3 3\n";
    const std::string output = runGame(drawMoves + "y\n" + drawMoves + "n\n");

    assert(countOccurrences(output, "結果: 引き分けです") == 2);
    assert(countOccurrences(output, "手番: 〇") >= 3);
    assert(output.find("ゲームを終了します") != std::string::npos);
}

void testRulesRejectAdditionalMoveAfterGameEnd() {
    GameRules rules;
    assert(rules.placeMark(0, 0) == MoveResult::Accepted);
    assert(rules.placeMark(1, 0) == MoveResult::Accepted);
    assert(rules.placeMark(0, 1) == MoveResult::Accepted);
    assert(rules.placeMark(1, 1) == MoveResult::Accepted);
    assert(rules.placeMark(0, 2) == MoveResult::Accepted);
    assert(rules.gameResult() == GameResult::CircleWon);

    const Mark turnBeforeMove = rules.currentTurn();
    assert(rules.placeMark(2, 2) == MoveResult::GameFinished);
    assert(rules.currentTurn() == turnBeforeMove);
    assert(rules.board().markAt(2, 2) == Mark::Empty);
}

}  // namespace

int main() {
    testCircleWinWithInputRejectionsAndRestart();
    testCrossWin();
    testDrawWithRestart();
    testRulesRejectAdditionalMoveAfterGameEnd();
}
