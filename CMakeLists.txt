cmake_minimum_required(VERSION 3.29)
project(MortalKombatR)

set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)
include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_IMAGE_INCLUDE_DIRS})

add_compile_definitions(toDeg=*180.0/3.14159265358979323846)
add_executable(MortalKombatR main.cpp
        src/Game.cpp
        include/Game.hpp
        include/ryvec2.hpp
        src/ryActor.cpp
        include/ryActor.hpp
        src/proletariat.cpp
        include/proletariat.hpp
        src/rysprite.cpp
        include/rysprite.hpp
        src/animated.cpp
        include/animated.hpp
        src/bourgeoisieBackground.cpp
        include/bourgeoisieBackground.hpp
        src/ship.cpp
        include/ship.hpp)

target_link_libraries(MortalKombatR ${SDqL2_LIBRARIES} ${SDL2_IMAGE_LIBRARIES})