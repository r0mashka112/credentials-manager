cmake_minimum_required(VERSION 3.19)
project(PasswordManagerProject)

set(CMAKE_CXX_STANDARD 17)

# Все .exe идут в корень build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

add_subdirectory(CredentialsManager)
add_subdirectory(DebuggerProtector)