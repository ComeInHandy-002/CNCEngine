#include "CommandQueue.h"

void CommandQueue::Push(std::unique_ptr<GCommand> cmd) {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        queue_.push(std::move(cmd));
    }
    cv_.notify_one();  // 唤醒子线程
}

std::unique_ptr<GCommand> CommandQueue::Pop() {
    std::unique_lock<std::mutex> lock(mtx_);
    cv_.wait(lock, [this] { return !queue_.empty() || stop_;
});

    if (stop_ && queue_.empty())
        return nullptr;

    auto cmd = std::move(queue_.front());
    queue_.pop();
    return cmd;
}

void CommandQueue::Stop() {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        stop_ = true;
    }
    cv_.notify_all();
}