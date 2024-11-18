cmake_minimum_required(VERSION 3.29)
project(MortalKombatR)

set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
set(LIBS sdl2  glew SDL2_image)

set(ALL_INCLUDE_DIRS "")
set(ALL_LIBRARY_DIRS "")
set(ALL_LIBRARIES "")

foreach(LIB ${LIBS})
    pkg_check_modules(${LIB} REQUIRED ${LIB})
    list(APPEND ALL_INCLUDE_DIRS ${${LIB}_INCLUDE_DIRS})
    list(APPEND ALL_LIBRARY_DIRS ${${LIB}_LIBRARY_DIRS})
    list(APPEND ALL_LIBRARIES ${${LIB}_LIBRARIES})
endforeach()

add_compile_definitions(toDeg=*180.0/3.14159265358979323846)
add_executable(MortalKombatR main.cpp
        src/Game.cpp
        include/Game.hpp
        util/ryvec2.hpp
        src/ryActor.cpp
        include/ryActor.hpp
        components/proletariat.cpp
        components/proletariat.hpp
        components/rysprite.cpp
        components/rysprite.hpp
        components/animated.cpp
        components/animated.hpp
        components/bourgeoisieBackground.cpp
        components/bourgeoisieBackground.hpp
        factory/baseBuilder.hpp
        factory/proletariatAndFriendsBuilder.hpp
        src/ryVertexArray.cpp
        include/ryVertexArray.hpp
        src/Shader.cpp
        include/Shader.hpp
        components/rysprite3d.cpp
        components/rysprite3d.hpp
        src/ship.cpp
        util/ryMath.cpp
        util/ryMath.hpp
        components/ryMoveComponent.cpp
        components/ryMoveComponent.hpp)

target_link_libraries(MortalKombatR ${ALL_LIBRARIES})