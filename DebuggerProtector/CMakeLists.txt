cmake_minimum_required(VERSION 3.19)
project(DebuggerProtector)

set(CMAKE_CXX_STANDARD 17)

add_executable(DebuggerProtector
    src/main.cpp

    src/core/DebuggerLoop.h
    src/core/DebuggerLoop.cpp

    src/utils/ConsoleLogger.h
)

target_include_directories(DebuggerProtector PRIVATE src)
