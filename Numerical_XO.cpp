#include "Numerical_XO.h"
#include <iostream>
#include <limits>

namespace {
    void clear_input() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, 0), used(10, false) {}

bool NumericalBoard::line_sum_15(int a, int b, int c) const {
    return a != 0 && b != 0 && c != 0 && (a + b + c == 15);
}

bool NumericalBoard::valid_num(int num, int symbol) const {
    if (num < 1 || num > 9 || used[num]) return false;
    return (symbol == 1) ? (num % 2 == 1) : (symbol == 2 && num % 2 == 0);
}

bool NumericalBoard::is_used(int num) const {
    return (num < 1 || num > 9) ? true : used[num];
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x(), y = move.get_y(), num = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != 0 || num < 1 || num > 9 || used[num])
        return false;

    bool odd_turn = (n_moves % 2 == 0);
    if (odd_turn && (num % 2 == 0)) return false;
    if (!odd_turn && (num % 2 == 1)) return false;

    board[x][y] = num;
    used[num] = true;
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; ++i) {
        if (line_sum_15(board[i][0], board[i][1], board[i][2])) return true;
        if (line_sum_15(board[0][i], board[1][i], board[2][i])) return true;
    }
    return line_sum_15(board[0][0], board[1][1], board[2][2]) ||
        line_sum_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return (n_moves == 9) && !is_win(player);
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x(), y = move.get_y(), num = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != num) return false;

    board[x][y] = 0;
    used[num] = false;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == 0) {
                for (int n = 1; n <= 9; ++n) {
                    if (valid_num(n, symbol)) {
                        moves.emplace_back(r, c, n);
                    }
                }
            }
        }
    }
    return moves;
}

NumericalAI::NumericalAI(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {}

bool NumericalAI::creates_line_15(const std::vector<std::vector<int>>& g, int r, int c, int val) const {
    auto sum_ok = [&](int a, int b, int d) {
        return a != 0 && b != 0 && d != 0 && (a + b + d == 15);
        };

    int v0 = (r == 0 && c == 0) ? val : g[0][0];
    int v1 = (r == 0 && c == 1) ? val : g[0][1];
    int v2 = (r == 0 && c == 2) ? val : g[0][2];
    int v3 = (r == 1 && c == 0) ? val : g[1][0];
    int v4 = (r == 1 && c == 1) ? val : g[1][1];
    int v5 = (r == 1 && c == 2) ? val : g[1][2];
    int v6 = (r == 2 && c == 0) ? val : g[2][0];
    int v7 = (r == 2 && c == 1) ? val : g[2][1];
    int v8 = (r == 2 && c == 2) ? val : g[2][2];

    return sum_ok(v0, v1, v2) || sum_ok(v3, v4, v5) || sum_ok(v6, v7, v8) ||
        sum_ok(v0, v3, v6) || sum_ok(v1, v4, v7) || sum_ok(v2, v5, v8) ||
        sum_ok(v0, v4, v8) || sum_ok(v2, v4, v6);
}

std::optional<bgf::Move<int>> NumericalAI::choose_move() {
    const auto* nb = dynamic_cast<const NumericalBoard*>(this->get_board_ptr());
    if (!nb) return std::nullopt;

    auto moves = nb->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    auto grid = nb->get_board_matrix();

    
    for (const auto& m : moves) {
        if (creates_line_15(grid, m.get_x(), m.get_y(), m.get_symbol())) {
            return m;
        }
    }

    
    int opp_sym = (this->symbol == 1) ? 2 : 1;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid[r][c] == 0) {
                for (int n = (opp_sym == 1 ? 1 : 2); n <= 9; n += 2) {
                    if (!nb->is_used(n) && creates_line_15(grid, r, c, n)) {
                        for (const auto& m : moves) {
                            if (m.get_x() == r && m.get_y() == c) {
                                return m;
                            }
                        }
                    }
                }
            }
        }
    }

  
    return moves.front();
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto make = [this](const std::string& label, int sym) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<NumericalAI>(name, sym);
        }
        return std::make_shared<bgf::Player<int>>(name, sym, bgf::PlayerType::HUMAN);
        };

    return {
        make("Player 1 (Odd: 1,3,5,7,9)", 1),
        make("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    const auto* b = dynamic_cast<const NumericalBoard*>(player.get_board_ptr());
    int sym = player.get_symbol();

    std::cout << player.get_name() << (sym == 1 ? " [Odd: 1,3,5,7,9]" : " [Even: 2,4,6,8]") << "\n";
    if (b) {
        std::cout << "Available: ";
        for (int n = (sym == 1 ? 1 : 2); n <= 9; n += 2) {
            if (!b->is_used(n)) std::cout << n << " ";
        }
        std::cout << "\n";
    }

    int r, c, n;
    std::cout << "Enter row (0-2), col (0-2), and number: ";
    if (!(std::cin >> r >> c >> n)) {
        clear_input();
        return std::nullopt;
    }
    if (!b || !b->valid_num(n, sym)) return std::nullopt;
    return bgf::Move<int>(r, c, n);
}
