#pragma once
#include "GCommand.h"
#include <condition_variable>
#include <memory>
#include <mutex>
#include <queue>

class CommandQueue {
public:
    // Push 一条指令，由主线程调用
    void Push(std::unique_ptr<GCommand> cmd);

    // Pop 一条指令，由子线程调用；收到 stop 标记返回 nullptr
    std::unique_ptr<GCommand> Pop();

    // 通知子线程退出
    void Stop();

private:
    std::queue<std::unique_ptr<GCommand>> queue_;
    std::mutex mtx_;
    std::condition_variable cv_;
    bool stop_ = false;
};