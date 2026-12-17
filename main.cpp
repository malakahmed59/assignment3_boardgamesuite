#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "memory-tic-tac-toe.h"
#include "Numerical_XO.h"
#include "FiveByFive.h"
#include "WordTicTacToe.h"
#include "InfinityTicTacToe.h"
#include "Diamond_XO.h"
#include "Misere_XO.h"
#include "FourByFour.h"
#include "Pyramid.h"
#include "SUS_Game.h"
#include "four-in-a-row_Game.h"

#include <iostream>
#include <limits>
#include <memory>
#include <exception>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_mttt() {
    auto ui = std::make_shared<mttt::MemoryConsoleUI>();
    auto board = std::make_shared<mttt::MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    std::cout << "\nActual board at end of game:\n";
    ui->display_board_matrix(board->get_board_matrix());
}

void play_numerical_xo() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_five_by_five() {
    auto ui = std::make_shared<FiveByFiveUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_tic_tac_toe() {
    try {
        auto ui = std::make_shared<WordConsoleUI>();
        auto board = std::make_shared<WordBoard>("dic.txt");
        auto players = ui->setup_players();

        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    }
    catch (const std::exception& e) {
        std::cout << "Word game error: " << e.what() << '\n';
        std::cout << "Make sure dic.txt is in the working directory.\n";
    }
}

void play_infinity_tic_tac_toe() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Diamond_xo() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Misere_xo() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n================================\n"
                  << "       FCAI Board Games Menu\n"
                  << "================================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. Memory Tic-Tac-Toe (3x3)\n"
                  << "3. Numerical Tic-Tac-Toe (3x3)\n"
                  << "4. 5x5 Tic-Tac-Toe\n"
                  << "5. Word Tic-Tac-Toe\n"
                  << "6. Infinity Tic-Tac-Toe\n"
                  << "7. Diamond_xo\n"
                  << "8. Misere_xo (3x3)\n"
                  << "9. 4x4 Tic-Tac-Toe\n"
                  << "10. Pyramid Tic-Tac-Toe\n"
                  << "11. SUS Game\n"
                  << "12. Four in a Row\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1:
                play_xo();
                break;

            case 2:
                play_mttt();
                break;

            case 3:
                play_numerical_xo();
                break;

            case 4:
                play_five_by_five();
                break;

            case 5:
                play_word_tic_tac_toe();
                break;

            case 6:
                play_infinity_tic_tac_toe();
                break;

            case 7:
                play_Diamond_xo();
                break;

            case 8:
                play_Misere_xo();
                break;

            case 9:
                play_four_by_four();
                break;

            case 10:
                play_pyramid();
                break;

            case 11:
                play_sus();
                break;

            case 12:
                play_four_in_a_row();
                break;

            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }

    return 0;
}
