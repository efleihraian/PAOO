cmake_minimum_required(VERSION 3.10)
project(lucrare6)
include_directories(inc)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
    add_compile_options(-Wall)
endif()

option(COPIERE_IMPLICITA "" OFF)
option(INCEARCA_COPIERE "" OFF)

foreach(opt COPIERE_IMPLICITA INCEARCA_COPIERE)
    if(${opt})
        add_definitions(-D${opt})
    endif()
endforeach()

add_executable(${PROJECT_NAME}
    inc/lucrare6/investment.hpp
    inc/lucrare6/mutex.hpp
    inc/lucrare6/lock.hpp
    inc/lucrare6/lock_partajat.hpp
    src/investment.cpp
    src/mutex.cpp
    src/lock.cpp
    src/lock_partajat.cpp
    src/main.cpp
)
