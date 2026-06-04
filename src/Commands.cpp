#include "Commands.h"
#include "MachineState.h"   // Execute 里要调 SetX/SetY/SetZ/SetSpindle
#include <cmath>            // std::isnan
#include <limits>           // std::numeric_limits::quiet_NaN
#include<array>

//构造函数 — 三个参数原样存
G00Command::G00Command(double x, double y, double z)
      : x_(x), y_(y), z_(z) {}

// Execute — 只更新非 NaN 的轴：
void G00Command::Execute(MachineState& state) const {
    if (!std::isnan(x_)) state.SetX(x_);
    if (!std::isnan(y_)) state.SetY(y_);
    if (!std::isnan(z_)) state.SetZ(z_);
}

//ToString — 返回 G-code 文本表示：
std::string G00Command::ToString() const {
    std::string s = "G00";
    if (!std::isnan(x_)) s += " X" + std::to_string(x_);
    if (!std::isnan(y_)) s += " Y" + std::to_string(y_);
    if (!std::isnan(z_)) s += " Z" + std::to_string(z_);
    return s;
}

//M03Command和M05Command（没有成员变量，不用构造函数）
void M03Command::Execute(MachineState& state) const {
    state.SetSpindle(true);
}

std::string M03Command::ToString() const {
    return "M03";
}

void M05Command::Execute(MachineState& state) const {
    state.SetSpindle(false);
}

std::string M05Command::ToString() const {
    return "M05";
}

//G01Command的实现
G01Command::G01Command(double x, double y, double z, double feed)
    :x_(x),y_(y),z_(z),feed_(feed){}

//GenerateTrajectory — 核心算法(插补算法)
void G01Command::GenerateTrajectory(double startX, double
  startY, double startZ) {
    trajectory_.clear();

    // 只对非 NaN 的轴做差值计算
    double dx = std::isnan(x_) ? 0.0 : x_ - startX;
    double dy = std::isnan(y_) ? 0.0 : y_ - startY;
    double dz = std::isnan(z_) ? 0.0 : z_ - startZ;

    double distance = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (distance < 1e-9) {
        // 起点终点重合，直接压入唯一一个点
        trajectory_.push_back({startX, startY, startZ});
        return;
    }

    double cycleTime = 0.1;  // 插补周期 0.1s
    double feedPerSec = feed_ / 60.0;  // mm/min → mm/s
    double totalTime = distance / feedPerSec;
    int steps = static_cast<int>(totalTime / cycleTime);
    if (steps < 1) steps = 1;

    trajectory_.reserve(steps + 1);  // 预分配，避免多次扩容

    double stepX = dx / steps;
    double stepY = dy / steps;
    double stepZ = dz / steps;

    for (int i = 0; i <= steps; ++i) {
        double px = startX + stepX * i;
        double py = startY + stepY * i;
        double pz = startZ + stepZ * i;
        trajectory_.push_back({px, py, pz});
    }
}

//为Execute设终点
void G01Command::Execute(MachineState& state) const{
    if (!std::isnan(x_)) state.SetX(x_);
    if (!std::isnan(y_)) state.SetY(y_);
    if (!std::isnan(z_)) state.SetZ(z_);
    if (!std::isnan(feed_)) state.SetFeedRate(feed_);
}

//ToString
std::string G01Command::ToString() const {
    std::string s = "G01";
    if (!std::isnan(x_)) s += " X" + std::to_string(x_);
    if (!std::isnan(y_)) s += " Y" + std::to_string(y_);
    if (!std::isnan(z_)) s += " Z" + std::to_string(z_);
    if (!std::isnan(feed_)) s += " F" +
std::to_string(feed_);
    return s;
}

//GetTrajectory
const std::vector<std::array<double, 3>>&
  G01Command::GetTrajectory() const {
    return trajectory_;
}