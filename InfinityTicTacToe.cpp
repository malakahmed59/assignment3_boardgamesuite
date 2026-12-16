#include "InfinityTicTacToe.h"
#include <iostream>
#include <limits>
#include <string>

namespace {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_infinity_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            char symbol = (i == 0) ? 'X' : 'O';
            std::string name;
            int type = 1;
            std::cout << "Enter Player " << symbol << " name: ";
            std::getline(std::cin >> std::ws, name);
            std::cout << "1. Human\\n2. Random Computer\\nChoose type: ";
            while (!(std::cin >> type) || type < 1 || type > 2) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Enter 1 or 2: ";
            }
            if (type == 2)
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            else
                players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        return players;
    }
}
InfinityBoard::InfinityBoard() : bgf::Board<char>(3,3,BLANK) {}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(r,c) || board[r][c] != BLANK ||
        (symbol != 'X' && symbol != 'O')) return false;
    board[r][c] = symbol;
    move_history.emplace_back(r,c);
    ++n_moves;
    // Keep only the six most recently placed marks (three per player).
    if (move_history.size() > 6) {
        auto oldest = move_history.front();
        move_history.pop_front();
        board[oldest.first][oldest.second] = BLANK;
    }
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& p) const {
    char s = p.get_symbol();
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}
bool InfinityBoard::is_draw(const bgf::Player<char>&) const { return false; }
std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == BLANK) moves.emplace_back(r,c,symbol);
    return moves;
}

InfinityConsoleUI::InfinityConsoleUI() : bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>,2> InfinityConsoleUI::setup_players() {
    return setup_infinity_players();
}
std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& p) {
    int r, c;
    std::cout << p.get_name() << " (" << p.get_symbol()
              << "), enter row and column (0-2): ";
    while (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column (0-2): ";
    }
    return bgf::Move<char>(r,c,p.get_symbol());
}
