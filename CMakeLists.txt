cmake
cmake_minimum_required(VERSION 3.16)
project(AimTrainer)
set(CMAKE_CXX_STANDARD 17)

find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

add_executable(AimTrainer main.cpp)
target_link_libraries(AimTrainer sfml-graphics sfml-window sfml-system sfml-audio)
