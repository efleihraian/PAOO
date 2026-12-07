cmake_minimum_required(VERSION 3.10)
project(tema3)
include_directories(inc)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
    add_compile_options(-Wall)
endif()

add_executable(${PROJECT_NAME}
    inc/tema3/punct.hpp
    inc/tema3/unitati.hpp
    inc/tema3/iforma.hpp
    inc/tema3/iscalabil.hpp
    inc/tema3/forma.hpp
    inc/tema3/cerc.hpp
    inc/tema3/poligon.hpp
    src/punct.cpp
    src/unitati.cpp
    src/forma.cpp
    src/cerc.cpp
    src/poligon.cpp
    src/main.cpp
)
