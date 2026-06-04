# CNCEngine

轻量级 G-code 解析与执行引擎 —— 用于展示 C++ 工程能力的面试 Demo。

## 项目定位

⚠️ **这不是工业 CNC 控制系统**，不涉及真实硬件。

它是一个学习型项目，展示以下能力：
- C++14 面向对象设计与命令模式
- G-code 文本解析（兼容有空格/无空格两种格式）
- DDA 浮点直线插补
- 多线程生产者-消费者队列
- Python AI 工具链集成（DeepSeek）

## 架构

```
用户输入 "切一个正方形"
    │
    ▼
┌──────────────────┐
│  Python AI 层    │  nlp_to_gcode() → DeepSeek API / mock 备用
│  (ai_tool.py)    │  REPL 交互，C++ 引擎常驻管道
└────────┬─────────┘
         │ G-code 文本
         ▼
┌──────────────────┐
│  GCodeParser     │  字符串 → unique_ptr<GCommand>
│  (C++)           │  G00X10Y20 和 G00 X10 Y20 两种格式兼容
└────────┬─────────┘
         │ 指令对象
         ▼
┌──────────────────┐
│  命令模式执行     │  GCommand::Execute(MachineState&)
│  G00/G01/M03/M05 │  G01: DDA 插补 → 轨迹点 vector
└────────┬─────────┘
         │ 修改状态
         ▼
┌──────────────────┐
│  MachineState    │  坐标 (X, Y, Z) + 主轴 + 进给率
└──────────────────┘
```

## 快速开始

### 环境要求

- CMake >= 3.10
- C++14 编译器（MSVC 2017+ / GCC 5+ / Clang 3.4+）
- Python 3.8+（仅 AI 工具链需要）
- DeepSeek API Key（可选，不配自动退到 mock）

### 构建

```bash
cmake -B cmake-build-debug
cmake --build cmake-build-debug
```

### 运行

```bash
# 管道：直接输入 G-code
echo "G00 X10 Y20 Z5" | cmake-build-debug/CNCEngine.exe

# AI 自然语言交互
python ai_tool.py
```

交互示例：

```
> 切一个正方形
[AI] Generated G-code: G00 X0 Y0 / G01 X10 Y0 F100 ...
[State] (0, 0, 0) spindle=OFF feed=100

> 主轴启动
[State] (0, 0, 0) spindle=ON feed=100        ← 状态跨轮累积

> quit
Engine stopped.
```

### 测试

```bash
cd cmake-build-debug && ctest
```

## 项目结构

```
CNCEngine/
├── include/
│   ├── MachineState.h      # 虚拟机床：坐标、主轴、进给率
│   ├── GCommand.h          # 命令抽象基类（纯虚函数）
│   ├── Commands.h          # G00Command / G01Command / M03 / M05
│   ├── GCodeParser.h       # 解析器（static 工厂方法）
│   └── CommandQueue.h      # 线程安全队列（mutex + condition_variable）
├── src/
│   ├── main.cpp            # REPL 入口（stdin → parse → execute → stdout）
│   ├── Commands.cpp        # 各指令 Execute / ToString
│   ├── GCodeParser.cpp     # 字符级扫描解析
│   ├── CommandQueue.cpp    # Push / Pop / Stop
│   └── tests/
│       └── test_commands.cpp  # Google Test（9 个用例）
├── ai_tool.py              # Python AI 工具链（REPL + DeepSeek + 管道通信）
├── CMakeLists.txt          # C++14 / FetchContent 自动下载 GTest
└── .env                    # DeepSeek API Key（已 gitignore）
```

## 支持的指令

| 指令 | 行为 | 示例 |
|------|------|------|
| G00 | 快速定位，直接更新坐标 | `G00 X10 Y20 Z5` / `G00X10Y20` |
| G01 | 直线插补，DDA 生成轨迹点 | `G01 X50 Y30 F100` |
| M03 | 主轴启动 | `M03` |
| M05 | 主轴停止 | `M05` |

## 技术要点

| 层面 | 具体实现 | 解决什么问题 |
|------|------|------|
| 设计模式 | Command Pattern，抽象基类 + 多态 | 指令可扩展，不破坏已有代码 |
| 内存管理 | `unique_ptr` + move 语义 | 所有权明确，零泄漏 |
| 解析器 | 字符级逐字节扫描 | 兼容 `G00 X10 Y20` 和 `G00X10Y20` |
| 未指定参数 | NaN 哨兵 | C++14 无 optional，用 `quiet_NaN()` 标记 |
| 插补 | 浮点 DDA，`reserve` 预分配 | 生成等步长轨迹，避免 vector 频繁扩容 |
| 多线程 | `mutex` + `condition_variable` | 生产者-消费者，线程休眠不占 CPU |
| 进程通信 | subprocess 管道 (stdin/stdout) | Python ↔ C++ 松耦合，各自独立编译 |
| AI 集成 | DeepSeek API + system prompt 约束 | 自然语言 → G-code，失败自动 fallback |
| 测试 | Google Test + FetchContent 自动拉取 | 9 个用例，`ctest` 一键跑 |

## 项目边界

### 可以说的

- 这是一个学习型 Demo，展示 C++ 工程能力
- 命令模式让每条 G-code 封装为独立类
- G01 用浮点 DDA 思想做直线插补
- Python 和 C++ 通过管道通信，未引入 HTTP/RPC 等重依赖
- NaN 哨兵是 C++14 约束下的务实选择

### 不该说的

- "实现了工业 CNC 控制系统"
- "支持真实机床硬件控制"
- "插补算法达到工业精度"
- "代码可以直接用在嵌入式 / STM32 上"

---

🤖 项目辅导中，详见 CLAUDE.md 会话记录。
