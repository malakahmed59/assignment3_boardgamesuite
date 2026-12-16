#include "WordTicTacToe.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_word_players() {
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
WordBoard::WordBoard(const std::string& filename)
    : bgf::Board<char>(3, 3, BLANK) {
    if (!load_dictionary(filename))
        throw std::runtime_error("Could not load a non-empty dictionary file: " + filename);
}

bool WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;
    std::string word;
    while (in >> word) {
        if (word.size() != 3) continue;
        std::transform(word.begin(), word.end(), word.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        if (std::all_of(word.begin(), word.end(),
            [](unsigned char ch) { return std::isalpha(ch) != 0; }))
            dictionary.push_back(word);
    }
    std::sort(dictionary.begin(), dictionary.end());
    dictionary.erase(std::unique(dictionary.begin(), dictionary.end()), dictionary.end());
    return !dictionary.empty();
}

bool WordBoard::is_dictionary_word(const std::string& word) const {
    return std::binary_search(dictionary.begin(), dictionary.end(), word);
}

bool WordBoard::has_completed_word() const {
    const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
    };
    for (const auto& line : lines) {
        std::string word;
        for (const auto& cell : line) {
            char letter = board[cell[0]][cell[1]];
            if (letter == BLANK) { word.clear(); break; }
            word += static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
        }
        if (word.size() == 3 && is_dictionary_word(word)) return true;
    }
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char letter = move.get_symbol();
    if (!in_bounds(r,c) || board[r][c] != BLANK ||
        !std::isalpha(static_cast<unsigned char>(letter))) return false;
    char owner = (n_moves % 2 == 0) ? 'X' : 'O';
    board[r][c] = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    ++n_moves;
    last_word_owner = has_completed_word() ? owner : '\0';
    return true;
}
bool WordBoard::is_win(const bgf::Player<char>& p) const {
    return last_word_owner == p.get_symbol();
}
bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && last_word_owner == '\0';
}
std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == BLANK)
                for (char letter = 'A'; letter <= 'Z'; ++letter)
                    moves.emplace_back(r,c,letter);
    (void)symbol;
    return moves;
}

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>,2> WordConsoleUI::setup_players() {
    return setup_word_players();
}
std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& p) {
    int r, c;
    char letter;
    std::cout << p.get_name() << " (" << p.get_symbol()
              << "), enter row, column (0-2) and a letter: ";
    while (!(std::cin >> r >> c >> letter) || r < 0 || r > 2 ||
           c < 0 || c > 2 || !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row column letter: ";
           }
    return bgf::Move<char>(r,c,static_cast<char>(std::toupper(static_cast<unsigned char>(letter))));
}

