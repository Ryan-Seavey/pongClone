cmake_minimum_required(VERSION 3.29)
project(MortalKombatR)

set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
set(LIBS sdl2 glew SDL2_image RapidJSON)

find_path(SOIL_INCLUDE_DIR SOIL.h
        PATH_SUFFIXES SOIL
)
find_library(SOIL_LIBRARY SOIL)

set(ALL_INCLUDE_DIRS "")
set(ALL_LIBRARY_DIRS "")
set(ALL_LIBRARIES "")

foreach(LIB ${LIBS})
    pkg_check_modules(${LIB} REQUIRED ${LIB})
    list(APPEND ALL_INCLUDE_DIRS ${${LIB}_INCLUDE_DIRS})
    list(APPEND ALL_LIBRARY_DIRS ${${LIB}_LIBRARY_DIRS})
    list(APPEND ALL_LIBRARIES ${${LIB}_LIBRARIES})
endforeach()

add_executable(MortalKombatR main.cpp
        Actor.cpp
        Actor.h
        CameraActor.cpp
        CameraActor.h
        CircleComponent.cpp
        CircleComponent.h
        Component.cpp
        Component.h
        Game.cpp
        Game.h
        Math.cpp
        Math.h
        Mesh.cpp
        Mesh.h
        MeshComponent.cpp
        MeshComponent.h
        MoveComponent.cpp
        MoveComponent.h
        PlaneActor.cpp
        PlaneActor.h
        Renderer.cpp
        Renderer.h
        Shader.cpp
        Shader.h
        SpriteComponent.cpp
        SpriteComponent.h
        Texture.cpp
        Texture.h
        VertexArray.cpp
        VertexArray.h

)

target_link_libraries(MortalKombatR ${ALL_LIBRARIES} SOIL)