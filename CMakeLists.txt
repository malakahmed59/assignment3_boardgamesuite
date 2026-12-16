cmake_minimum_required(VERSION 3.20)
project(assignment3_boardgamesuite CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(assignment3_boardgamesuite
        main.cpp
        XO_Game.cpp
        memory-tic-tac-toe.cpp
        Numerical_XO.cpp
        FiveByFive.cpp
        WordTicTacToe.cpp
        InfinityTicTacToe.cpp
        Diamond_XO.cpp
        Misere_XO.cpp
        FourByFour.cpp
        Pyramid.cpp
)

configure_file(dic.txt ${CMAKE_CURRENT_BINARY_DIR}/dic.txt COPYONLY)

if (WIN32)
    add_executable(xo_gui WIN32 XO-Windows.cpp XO_Game.cpp)
endif ()
