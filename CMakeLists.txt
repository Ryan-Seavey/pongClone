cmake_minimum_required(VERSION 3.29)
project(MortalKombatR)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)


add_executable(MortalKombatR main.cpp
        Game.cpp
        Game.hpp
        ryvec2.hpp
        ryActor.cpp
        ryActor.hpp
        proletariat.cpp
        proletariat.hpp)

target_link_libraries(MortalKombatR PRIVATE SDL2::SDL2)
