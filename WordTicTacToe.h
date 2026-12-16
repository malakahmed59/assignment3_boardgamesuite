#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class WordBoard : public bgf::Board<char> {
    static constexpr char BLANK = ' ';
    std::vector<std::string> dictionary;
    char last_word_owner = '\0';
    bool load_dictionary(const std::string& filename);
    bool is_dictionary_word(const std::string& word) const;
    bool has_completed_word() const;
public:
    explicit WordBoard(const std::string& dictionary_file = "dic.txt");
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
