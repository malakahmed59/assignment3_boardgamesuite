#include "Numerical_XO.h"
#include <iostream>
#include <limits>

namespace {
    void clear_cin() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

Numerical_Board::Numerical_Board()
    : bgf::Board<int>(3, 3, 0), used_numbers(10, false) {
}

bool Numerical_Board::is_number_used(int num) const {
    if (num < 1 || num > 9) return true;
    return used_numbers[num];
}

bool Numerical_Board::is_valid_number_for_symbol(int num, int symbol) const {
    if (num < 1 || num > 9) return false;
    if (used_numbers[num]) return false;

    // symbol == 1 -> Odd numbers (1, 3, 5, 7, 9)
    // symbol == 2 -> Even numbers (2, 4, 6, 8)
    if (symbol == 1) {
        return (num % 2) == 1;
    }
    if (symbol == 2) {
        return (num % 2) == 0;
    }
    return false;
}

bool Numerical_Board::has_line_sum_15() const {
    // Check rows
    for (int r = 0; r < 3; ++r) {
        if (board[r][0] != 0 && board[r][1] != 0 && board[r][2] != 0) {
            if (board[r][0] + board[r][1] + board[r][2] == 15) {
                return true;
            }
        }
    }

    // Check columns
    for (int c = 0; c < 3; ++c) {
        if (board[0][c] != 0 && board[1][c] != 0 && board[2][c] != 0) {
            if (board[0][c] + board[1][c] + board[2][c] == 15) {
                return true;
            }
        }
    }

    // Check main diagonal
    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0) {
        if (board[0][0] + board[1][1] + board[2][2] == 15) {
            return true;
        }
    }

    // Check anti-diagonal
    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0) {
        if (board[0][2] + board[1][1] + board[2][0] == 15) {
            return true;
        }
    }

    return false;
}

bool Numerical_Board::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != 0) return false;
    if (num < 1 || num > 9 || used_numbers[num]) return false;

    board[x][y] = num;
    used_numbers[num] = true;
    ++n_moves;
    return true;
}

bool Numerical_Board::is_win(const bgf::Player<int>& /*player*/) const {
    // Any line (row, column, or diagonal) summing to 15 wins for the active player
    // who just completed that line.
    return has_line_sum_15();
}

bool Numerical_Board::is_draw(const bgf::Player<int>& player) const {
    return (n_moves == 9) && !is_win(player);
}

bool Numerical_Board::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] == 0 || board[x][y] != num) return false;

    board[x][y] = 0;
    if (num >= 1 && num <= 9) {
        used_numbers[num] = false;
    }
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<int>> Numerical_Board::clone() const {
    return std::make_unique<Numerical_Board>(*this);
}

std::vector<bgf::Move<int>> Numerical_Board::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    if (symbol != 1 && symbol != 2) return moves;

    std::vector<int> allowed_nums;
    for (int num = 1; num <= 9; ++num) {
        if (is_valid_number_for_symbol(num, symbol)) {
            allowed_nums.push_back(num);
        }
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == 0) {
                for (int num : allowed_nums) {
                    moves.emplace_back(r, c, num);
                }
            }
        }
    }
    return moves;
}

Numerical_UI::Numerical_UI() : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> Numerical_UI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (Odd: 1,3,5,7,9)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2 (Even: 2,4,6,8)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    auto make_player = [](const std::string& name, int symbol, bgf::PlayerType type)
        -> std::shared_ptr<bgf::Player<int>> {
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        }
        return std::make_shared<bgf::Player<int>>(name, symbol, type);
    };

    return {
        make_player(name1, 1, type1),
        make_player(name2, 2, type2)
    };
}

std::optional<bgf::Move<int>> Numerical_UI::get_human_move(const bgf::Player<int>& player) {
    const auto* num_board = dynamic_cast<const Numerical_Board*>(player.get_board_ptr());
    int symbol = player.get_symbol();
    std::string group_label = (symbol == 1) ? "ODD (1, 3, 5, 7, 9)" : "EVEN (2, 4, 6, 8)";

    std::cout << player.get_name() << "'s turn [" << group_label << "]\n";
    if (num_board) {
        std::cout << "Available numbers: ";
        bool first = true;
        for (int n = (symbol == 1 ? 1 : 2); n <= 9; n += 2) {
            if (!num_board->is_number_used(n)) {
                if (!first) std::cout << ", ";
                std::cout << n;
                first = false;
            }
        }
        std::cout << "\n";
    }

    int row = -1, col = -1, num = -1;
    std::cout << "Enter row (0-2), col (0-2), and number: ";
    if (!(std::cin >> row >> col >> num)) {
        clear_cin();
        std::cout << "Invalid input format.\n";
        return std::nullopt;
    }

    bool valid_parity = (symbol == 1) ? (num >= 1 && num <= 9 && num % 2 == 1)
                                    : (num >= 2 && num <= 8 && num % 2 == 0);
    if (!valid_parity) {
        std::cout << "Number must be " << group_label << " and not yet used.\n";
        return std::nullopt;
    }

    if (num_board && num_board->is_number_used(num)) {
        std::cout << "Number " << num << " has already been used.\n";
        return std::nullopt;
    }

    return bgf::Move<int>(row, col, num);
}
