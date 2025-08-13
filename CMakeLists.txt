cmake_minimum_required(VERSION 3.16)
project(nes_skeleton CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

file(GLOB SRC_FILES
    src/*.cpp
)

add_executable(nes ${SRC_FILES})
target_link_libraries(nes ${SDL2_LIBRARIES})
