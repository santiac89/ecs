cmake_minimum_required(VERSION 3.10.0)
project(ecs VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)

# Generate compile_commands.json for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(ecs-editor)
add_subdirectory(ecs-game)
