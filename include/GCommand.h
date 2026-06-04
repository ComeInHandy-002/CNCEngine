#pragma once
#include <string>

class MachineState;  // 前向声明，不包含头文件

class GCommand {
public:
    virtual ~GCommand() = default;//虚析构函数，确保 delete 基类指针时能正确调用子类析构
    virtual void Execute(MachineState& state) const = 0;
    virtual std::string ToString() const = 0;
};