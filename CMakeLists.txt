cmake_minimum_required(VERSION 3.20)

project (swiss-cheese-bot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# set(CMAKE_BUILD_TYPE Release)

add_executable(chess
  src/main.cpp
  src/board/bitboard.cpp
  src/board/state.cpp
  src/board/utils.cpp
  src/board/global.cpp
)

target_compile_options(chess PRIVATE
  -Wall
  -Wextra
  -Wpedantic
)
