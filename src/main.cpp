#include <iostream>
#include <string>
#include "Commands.h"
#include "GCodeParser.h"
#include "MachineState.h"

int main() {
    MachineState state;
    std::string line;

    while (std::getline(std::cin, line)) {
        auto cmd = GCodeParser::Parse(line);
        if (cmd) {
            cmd->Execute(state);
            state.Print();         // 每执行一条就输出状态
            std::cout.flush();     // 立即刷新，不让 Python 等
        }
    }
    return 0;
}