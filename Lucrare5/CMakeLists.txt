cmake_minimum_required(VERSION 3.10)
project(lucrare5)
include_directories(inc)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
    add_compile_options(-Wall)
endif()

option(ATRIBUIRE_NAIVA "" OFF)
option(UITA_BAZA "" OFF)

foreach(opt ATRIBUIRE_NAIVA UITA_BAZA)
    if(${opt})
        add_definitions(-D${opt})
    endif()
endforeach()

add_executable(${PROJECT_NAME}
    inc/lucrare5/bitmap.hpp
    inc/lucrare5/widget.hpp
    inc/lucrare5/customer.hpp
    src/bitmap.cpp
    src/widget.cpp
    src/customer.cpp
    src/main.cpp
)
