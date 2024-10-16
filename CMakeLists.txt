cmake_minimum_required(VERSION 3.29)
project(MortalKombatR)

set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)
include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_IMAGE_INCLUDE_DIRS})

add_executable(MortalKombatR main.cpp
        Game.cpp
        Game.hpp
        ryvec2.hpp
        ryActor.cpp
        ryActor.hpp
        proletariat.cpp
        proletariat.hpp)

target_link_libraries(MortalKombatR ${SDL2_LIBRARIES} ${SDL2_IMAGE_LIBRARIES})