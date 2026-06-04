#pragma once
#include "GCommand.h"
#include <memory>
#include <string>

class GCodeParser {
public:
    // 成功返回指令对象，失败（空行/注释/未知指令）返回 nullptr
    static std::unique_ptr<GCommand> Parse(const std::string&
line);
};

/*static 表示这个函数属于类本身，不需要创建 GCodeParser
实例就能调用：*/

//auto cmd = GCodeParser::Parse("G00 X10");  直接用，不用GCodeParser parser;