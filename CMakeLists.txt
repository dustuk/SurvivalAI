cmake_minimum_required(VERSION 4.4)
project(SurvivalAI)

set(CMAKE_CXX_STANDARD 20)

find_package(raylib REQUIRED)


add_executable(SurvivalAI src/main.cpp
        src/Renderer.cpp
        src/Renderer.h
        src/Agent.cpp
        src/Agent.h
        src/Environment.cpp
        src/Environment.h
        src/Config.h)

target_link_libraries(SurvivalAI PRIVATE raylib)