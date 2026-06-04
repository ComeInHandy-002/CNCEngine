#include <gtest/gtest.h>
  #include <cmath>
  #include "Commands.h"
  #include "MachineState.h"

  // ===== G00 测试 =====

  TEST(G00Test, ExecuteSetsAllAxes) {
      MachineState s;
      G00Command cmd(10, 20, 5);
      cmd.Execute(s);
      EXPECT_DOUBLE_EQ(s.X(), 10.0);
      EXPECT_DOUBLE_EQ(s.Y(), 20.0);
      EXPECT_DOUBLE_EQ(s.Z(), 5.0);
  }

  TEST(G00Test, NanSkipsAxis) {
      MachineState s;
      s.SetX(1); s.SetY(2); s.SetZ(3);
      double nan = std::numeric_limits<double>::quiet_NaN();
      G00Command cmd(100, nan, nan);
      cmd.Execute(s);
      EXPECT_DOUBLE_EQ(s.X(), 100.0);  // 更新
      EXPECT_DOUBLE_EQ(s.Y(), 2.0);    // 保持原值
      EXPECT_DOUBLE_EQ(s.Z(), 3.0);    // 保持原值
  }

  TEST(G00Test, ToStringContainsAxes) {
      G00Command cmd(10, 20, 5);
      std::string s = cmd.ToString();
      EXPECT_NE(s.find("G00"), std::string::npos);
      EXPECT_NE(s.find("X10"), std::string::npos);
      EXPECT_NE(s.find("Y20"), std::string::npos);
      EXPECT_NE(s.find("Z5"),  std::string::npos);
  }

  // ===== M03 / M05 测试 =====

  TEST(MCodeTest, M03TurnsSpindleOn) {
      MachineState s;
      EXPECT_FALSE(s.SpindleOn());
      M03Command cmd;
      cmd.Execute(s);
      EXPECT_TRUE(s.SpindleOn());
  }

  TEST(MCodeTest, M05TurnsSpindleOff) {
      MachineState s;
      s.SetSpindle(true);
      M05Command cmd;
      cmd.Execute(s);
      EXPECT_FALSE(s.SpindleOn());
  }

  // ===== G01 测试 =====

  TEST(G01Test, TrajectoryCount) {
      // (10,10) → (50,30), F100, 预期 269 步
      G01Command cmd(50, 30,
  std::numeric_limits<double>::quiet_NaN(), 100);
      cmd.GenerateTrajectory(10, 10, 0);
      const auto& t = cmd.GetTrajectory();
      EXPECT_EQ(t.size(), 269u);
  }

  TEST(G01Test, TrajectoryEndpoints) {
      G01Command cmd(50, 30,
  std::numeric_limits<double>::quiet_NaN(), 100);
      cmd.GenerateTrajectory(10, 10, 0);
      const auto& t = cmd.GetTrajectory();
      EXPECT_NEAR(t.front()[0], 10.0, 0.001);
      EXPECT_NEAR(t.front()[1], 10.0, 0.001);
      EXPECT_NEAR(t.back()[0],  50.0, 0.001);
      EXPECT_NEAR(t.back()[1],  30.0, 0.001);
  }

  TEST(G01Test, ZeroDistanceSinglePoint) {
      // 起点终点相同 → 1 个点
      G01Command cmd(10, 10, 0, 100);
      cmd.GenerateTrajectory(10, 10, 0);
      EXPECT_EQ(cmd.GetTrajectory().size(), 1u);
  }

  TEST(G01Test, ExecuteUpdatesState) {
      MachineState s;
      G01Command cmd(50, 30,
  std::numeric_limits<double>::quiet_NaN(), 200);
      cmd.Execute(s);
      EXPECT_DOUBLE_EQ(s.X(), 50.0); // 未指定 → 保持
      EXPECT_DOUBLE_EQ(s.Y(), 30.0);
      EXPECT_DOUBLE_EQ(s.Z(), 0.0);
      EXPECT_DOUBLE_EQ(s.FeedRate(), 200.0);
  }
// ===== Parser 测试 =====
#include "GCodeParser.h"

TEST(ParserTest, G00Valid) {
      auto cmd = GCodeParser::Parse("G00 X10 Y20 Z5");
      ASSERT_NE(cmd, nullptr);
      EXPECT_NE(cmd->ToString().find("G00"),
  std::string::npos);
  }

TEST(ParserTest, EmptyLineReturnsNull) {
      EXPECT_EQ(GCodeParser::Parse(""), nullptr);
      EXPECT_EQ(GCodeParser::Parse("  "), nullptr);
  }

TEST(ParserTest, CommentReturnsNull) {
      EXPECT_EQ(GCodeParser::Parse("; comment"), nullptr);
  }

TEST(ParserTest, UnknownCodeReturnsNull) {
      EXPECT_EQ(GCodeParser::Parse("G99 X100"), nullptr);
  }

TEST(ParserTest, LowerCaseParsed) {
      auto cmd = GCodeParser::Parse("  g00 x15 y25  ");
      ASSERT_NE(cmd, nullptr);
      EXPECT_NE(cmd->ToString().find("G00"),
  std::string::npos);
  }