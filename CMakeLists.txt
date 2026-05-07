cmake_minimum_required(VERSION 3.16)
project(CapacitorSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets)
find_package(OpenMP REQUIRED)

set(SOURCES
    main.cpp
    #util.cpp
    physics.cpp
    raytrace.cpp
    widget.cpp
)

set(HEADERS
    util.h
    config.h
    physics.h
    raytrace.h
    widget.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME}
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    OpenMP::OpenMP_CXX
)

#if(OpenMP_CXX_FOUND)
    #target_link_libraries(${PROJECT_NAME} OpenMP::OpenMP_CXX)
#endif()

#target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)


# Optimization flags
target_compile_options(CapacitorSim PUBLIC -fopenmp -O3 -march=native)
