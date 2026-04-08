cmake_minimum_required(VERSION 3.16)
project(WindmillEnvironmentSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(
    windmill_sim
    main.cpp
    scene.cpp
    objects.cpp
    weather.cpp
    lighting.cpp
    camera.cpp
    input.cpp
    utils.cpp
)

target_include_directories(windmill_sim PRIVATE ${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS})
target_link_libraries(windmill_sim PRIVATE OpenGL::GL OpenGL::GLU GLUT::GLUT)
