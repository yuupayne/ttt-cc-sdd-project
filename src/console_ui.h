#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "game_rules.h"

#include <cstddef>
#include <iosfwd>
#include <string>

class ConsoleUi {
public:
    ConsoleUi(std::istream& input, std::ostream& output);

    void run();

    static bool parseMoveInput(
        const std::string& input,
        std::size_t& row,
        std::size_t& column);

private:
    void displayBoard(const GameRules& rules) const;
    void displayResult(GameResult result) const;
    void displayMoveError(MoveResult result) const;
    bool askToRestart() const;

    std::istream& input_;
    std::ostream& output_;
};

#endif
