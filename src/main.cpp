#include "console_ui.h"

#include <iostream>

int main() {
    ConsoleUi ui(std::cin, std::cout);
    ui.run();
    return 0;
}
