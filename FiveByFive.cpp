#include "FiveByFive.h"
#include <iostream>
#include <limits>
#include <string>

namespace {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_five_players() {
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
FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {

    int r = move.get_x(), c = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != BLANK ||
        (s != 'X' && s != 'O') || n_moves >= 24) return false;
    board[r][c] = s;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_threes(char s) const {
    int count = 0;
    const int dirs[4][2] = {{0,1}, {1,0}, {1,1}, {1,-1}};
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] != s) continue;
            for (const auto& d : dirs) {
                int r2 = r + 2*d[0], c2 = c + 2*d[1];
                if (in_bounds(r2, c2) &&
                    board[r+d[0]][c+d[1]] == s && board[r2][c2] == s) ++count;
            }
        }
    return count;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& p) const {
    if (n_moves != 24) return false;
    char s = p.get_symbol(), other = (s == 'X') ? 'O' : 'X';
    return count_threes(s) > count_threes(other);
}
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& p) const {
    if (n_moves != 24) return false;
    char s = p.get_symbol(), other = (s == 'X') ? 'O' : 'X';
    return count_threes(s) < count_threes(other);
}
bool FiveByFiveBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 24 && count_threes('X') == count_threes('O');
}
std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (board[r][c] == BLANK && n_moves < 24) moves.emplace_back(r,c,symbol);
    return moves;
}

FiveByFiveUI::FiveByFiveUI() : bgf::ConsoleUI<char>(2) {}
std::array<std::shared_ptr<bgf::Player<char>>,2> FiveByFiveUI::setup_players() {
    return setup_five_players();
}
std::optional<bgf::Move<char>> FiveByFiveUI::get_human_move(const bgf::Player<char>& p) {
    int r, c;
    std::cout << p.get_name() << " (" << p.get_symbol()
              << "), enter row and column (0-4): ";
    while (!(std::cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column (0-4): ";
    }
    return bgf::Move<char>(r, c, p.get_symbol());
}

