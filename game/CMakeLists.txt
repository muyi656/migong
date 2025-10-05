cmake_minimum_required(VERSION 3.10)
project(MazeGame)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# 添加可执行文件
add_executable(maze_game
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Map.cpp
    src/Utils.cpp
)

# 链接必要的库
target_link_libraries(maze_game pthread)
