#pragma once
#include <array>
#include <vector>
#include "GCommand.h"


class G00Command : public GCommand {
public:
    G00Command(double x, double y, double z);
    void Execute(MachineState& state) const override;
    std::string ToString() const override;
private:
    double x_, y_, z_;
};

class M03Command : public GCommand {
public:
    void Execute(MachineState& state) const override;
    std::string ToString() const override;
};

class M05Command : public GCommand {
public:
    void Execute(MachineState& state) const override;
    std::string ToString() const override;
};

class G01Command : public GCommand{
public:
    G01Command(double x,double y, double z,double feed);

    // 必须先调用一次，传入起点坐标
    void GenerateTrajectory(double startX, double startY,
double startZ);

    // 只设终点和进给率
    void Execute(MachineState& state) const override;
    std::string ToString() const override;

    const std::vector<std::array<double, 3>>& GetTrajectory()
 const;

private:
    double x_, y_, z_, feed_;
    std::vector<std::array<double, 3>> trajectory_;
};