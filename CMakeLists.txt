cmake_minimum_required(VERSION 3.20)
project(assignment3_boardgamesuite)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(assignment3_boardgamesuite
        main.cpp
        BoardGame_Framework.h
        XO_Game.h
        XO_Game.cpp
        memory-tic-tac-toe.h
        memory-tic-tac-toe.cpp
        Numerical_XO.h
        Numerical_XO.cpp
        FiveByFive.h
        FiveByFive.cpp
        WordTicTacToe.h
        WordTicTacToe.cpp
        InfinityTicTacToe.h
        InfinityTicTacToe.cpp
        Diamond_XO.h
        Diamond_XO.cpp
        Misere_XO.h
        Misere_XO.cpp
        FourByFour.h
        FourByFour.cpp
        Pyramid.h
        Pyramid.cpp
        SUS_Game.h
        SUS_Game.cpp
        four-in-a-row_Game.h
        four-in-a-row_Game.cpp
)

add_custom_command(TARGET assignment3_boardgamesuite POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/dic.txt"
        "$<TARGET_FILE_DIR:assignment3_boardgamesuite>/dic.txt"
)
