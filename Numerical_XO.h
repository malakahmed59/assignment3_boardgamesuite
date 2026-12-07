#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Numerical_Board : public bgf::Board<int> {
private:
    std::vector<bool> used_numbers;

    bool is_valid_number_for_symbol(int num, int symbol) const;
    bool has_line_sum_15() const;

public:
    Numerical_Board();

    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    bool undo_move(const bgf::Move<int>& move) override;
    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

    bool is_number_used(int num) const;
};

class Numerical_UI : public bgf::ConsoleUI<int> {
public:
    Numerical_UI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
