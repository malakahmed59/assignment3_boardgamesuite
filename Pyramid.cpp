#include "Pyramid.h"
#include <algorithm>
#include <iostream>
#include <limits>

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, WALL) {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (is_pyramid_cell(r, c)) {
                board[r][c] = BLANK;
            }
        }
    }
}

bool PyramidBoard::is_pyramid_cell(int r, int c) const {
    if (r == 0) return c == 2;
    if (r == 1) return c >= 1 && c <= 3;
    if (r == 2) return c >= 0 && c <= 4;
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (sym != 'X' && sym != 'O') return false;
    if (!in_bounds(x, y) || !is_pyramid_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || !is_pyramid_cell(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    if (n_moves > 0) --n_moves;
    return true;
}

bool PyramidBoard::has_three_in_line(char sym) const {
    // Winning lines of length 3 within the pyramid shape
    static const int lines[7][3][2] = {
        // Middle row horizontal
        { {1, 1}, {1, 2}, {1, 3} },
        // Bottom row horizontals
        { {2, 0}, {2, 1}, {2, 2} },
        { {2, 1}, {2, 2}, {2, 3} },
        { {2, 2}, {2, 3}, {2, 4} },
        // Center column vertical
        { {0, 2}, {1, 2}, {2, 2} },
        // Left & right pyramid diagonals
        { {0, 2}, {1, 1}, {2, 0} },
        { {0, 2}, {1, 3}, {2, 4} }
    };

    for (const auto& line : lines) {
        int r0 = line[0][0], c0 = line[0][1];
        int r1 = line[1][0], c1 = line[1][1];
        int r2 = line[2][0], c2 = line[2][1];
        if (board[r0][c0] == sym && board[r1][c1] == sym && board[r2][c2] == sym) {
            return true;
        }
    }
    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    if (has_three_in_line(opp)) return false;
    return n_moves == 9;
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (is_pyramid_cell(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    auto copy = std::make_unique<PyramidBoard>();
    copy->board = this->board;
    copy->n_moves = this->n_moves;
    return copy;
}

PyramidAIPlayer::PyramidAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char PyramidAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int PyramidAIPlayer::minimax(PyramidBoard& b, int depth, bool is_ai_turn) const {
    char ai_sym = symbol;
    char opp_sym = opponent_symbol();

    if (b.has_three_in_line(ai_sym)) return 100 - depth;
    if (b.has_three_in_line(opp_sym)) return -100 + depth;
    if (b.get_n_moves() >= 9) return 0;

    char turn_sym = is_ai_turn ? ai_sym : opp_sym;
    auto moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) return 0;

    int best = is_ai_turn ? -1000 : 1000;
    for (const auto& m : moves) {
        b.update_board(m);
        int val = minimax(b, depth + 1, !is_ai_turn);
        b.undo_move(m);

        if (is_ai_turn) best = std::max(best, val);
        else            best = std::min(best, val);
    }
    return best;
}

std::optional<bgf::Move<char>> PyramidAIPlayer::choose_move() {
    auto* pb = dynamic_cast<PyramidBoard*>(const_cast<bgf::Board<char>*>(boardPtr));
    if (!pb) return std::nullopt;

    auto moves = pb->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -10000;
    bgf::Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        pb->update_board(m);
        int score = minimax(*pb, 0, false);
        pb->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto make_p = [](const std::string& label, char sym) {
        std::string name;
        int choice = 1;
        std::cout << "Enter " << label << " name: ";
        std::getline(std::cin >> std::ws, name);
        std::cout << "Choose type (1. Human, 2. Random, 3. Smart AI): ";
        while (!(std::cin >> choice) || choice < 1 || choice > 3) {
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        }
        if (choice == 2) {
            return std::static_pointer_cast<bgf::Player<char>>(
                std::make_shared<bgf::RandomPlayer<char>>(name, sym));
        }
        if (choice == 3) {
            return std::static_pointer_cast<bgf::Player<char>>(
                std::make_shared<PyramidAIPlayer>(name, sym));
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return { make_p("Player 1 (X)", 'X'), make_p("Player 2 (O)", 'O') };
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row (0-2) and col (0-4): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}