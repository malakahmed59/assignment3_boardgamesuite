ZAcmake_minimum_required(VERSION 3.20)
project(assignment3_boardgamesuite)

set(CMAKE_CXX_STANDARD 17)

add_executable(assignment3_boardgamesuite
        main.cpp
        XO_Game.cpp
        XO_Game.h
        BoardGame_Framework.h
        memory-tic-tac-toe.h
        memory-tic-tac-toe.cpp
        XO-Windows.cpp
        Misere_XO.h
        Misere_XO.cpp
        Diamond_XO.h
        Diamond_XO.cpp
)