cmake_minimum_required(VERSION 3.10)
project(CNCEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Google Test
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY
        https://github.com/google/googletest.git
        GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

# 业务代码库
add_library(CNCEngineLib STATIC
        src/Commands.cpp
        src/GCodeParser.cpp
        src/CommandQueue.cpp
)
target_include_directories(CNCEngineLib PUBLIC
        include)

# Demo 可执行文件
add_executable(CNCEngine src/main.cpp)
target_link_libraries(CNCEngine PRIVATE CNCEngineLib)

# 单元测试
enable_testing()
add_executable(CNCEngineTests
        src/tests/test_commands.cpp
)
target_link_libraries(CNCEngineTests PRIVATE
        CNCEngineLib
        GTest::gtest_main)
target_include_directories(CNCEngineTests PRIVATE
        include)
include(GoogleTest)
gtest_discover_tests(CNCEngineTests)