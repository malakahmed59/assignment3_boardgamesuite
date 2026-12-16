#include "FourByFour.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace {
    bool is_orthogonal_adjacent(int r1, int c1, int r2, int c2) {
        int dr = (r1 > r2) ? (r1 - r2) : (r2 - r1);
        int dc = (c1 > c2) ? (c1 - c2) : (c2 - c1);
        return (dr + dc) == 1;
    }

    int count_three_in_a_row(const std::vector<std::vector<char>>& grid, char sym) {
        int count = 0;
        const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                if (grid[r][c] != sym) continue;
                for (const auto& d : dirs) {
                    int r1 = r + d[0], c1 = c + d[1];
                    int r2 = r + 2 * d[0], c2 = c + 2 * d[1];
                    if (r1 >= 0 && r1 < 4 && c1 >= 0 && c1 < 4 &&
                        r2 >= 0 && r2 < 4 && c2 >= 0 && c2 < 4 &&
                        grid[r1][c1] == sym && grid[r2][c2] == sym) {
                        ++count;
                    }
                }
            }
        }
        return count;
    }
}

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    // Initial 4 pieces per player on top and bottom rows without immediate 3-in-a-row
    board[0][0] = 'X'; board[0][1] = 'O'; board[0][2] = 'X'; board[0][3] = 'O';
    board[3][0] = 'O'; board[3][1] = 'X'; board[3][2] = 'O'; board[3][3] = 'X';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    auto orig = move.get_origin().value();
    int from_x = orig.first;
    int from_y = orig.second;
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (sym != 'X' && sym != 'O') return false;
    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[from_x][from_y] != sym) return false;
    if (board[to_x][to_y] != BLANK) return false;
    if (!is_orthogonal_adjacent(from_x, from_y, to_x, to_y)) return false;

    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = sym;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    auto orig = move.get_origin().value();
    int from_x = orig.first;
    int from_y = orig.second;
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[to_x][to_y] != sym || board[from_x][from_y] != BLANK) return false;

    board[to_x][to_y] = BLANK;
    board[from_x][from_y] = sym;
    if (n_moves > 0) --n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return count_three_in_a_row(board, player.get_symbol()) > 0;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    if (count_three_in_a_row(board, opp) > 0) return false;
    return n_moves >= 60; // Move cap to prevent endless shuffling
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dr[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK) {
                    moves.emplace_back(nr, nc, symbol, r, c);
                }
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    auto copy = std::make_unique<FourByFourBoard>();
    copy->board = this->board;
    copy->n_moves = this->n_moves;
    return copy;
}

int FourByFourBoard::evaluate(char ai_sym, char opp_sym) const {
    int ai_threes = count_three_in_a_row(board, ai_sym);
    int opp_threes = count_three_in_a_row(board, opp_sym);
    if (ai_threes > 0) return 1000;
    if (opp_threes > 0) return -1000;

    int score = 0;
    // Slight preference for central 2x2 cells
    for (int r = 1; r <= 2; ++r) {
        for (int c = 1; c <= 2; ++c) {
            if (board[r][c] == ai_sym) score += 5;
            else if (board[r][c] == opp_sym) score -= 5;
        }
    }
    return score;
}

FourByFourAIPlayer::FourByFourAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char FourByFourAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourByFourAIPlayer::minimax(FourByFourBoard& b, int depth, int max_depth, bool is_ai_turn) const {
    bgf::Player<char> ai_p("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("Opp", opponent_symbol(), bgf::PlayerType::AI);

    if (b.is_win(ai_p)) return 1000 - depth;
    if (b.is_win(opp_p)) return -1000 + depth;
    if (depth >= max_depth || b.get_n_moves() >= 60) {
        return b.evaluate(symbol, opponent_symbol());
    }

    char turn_sym = is_ai_turn ? symbol : opponent_symbol();
    auto moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) return b.evaluate(symbol, opponent_symbol());

    int best = is_ai_turn ? -100000 : 100000;
    for (const auto& m : moves) {
        b.update_board(m);
        int val = minimax(b, depth + 1, max_depth, !is_ai_turn);
        b.undo_move(m);

        if (is_ai_turn) best = std::max(best, val);
        else            best = std::min(best, val);
    }
    return best;
}

std::optional<bgf::Move<char>> FourByFourAIPlayer::choose_move() {
    auto* fb = dynamic_cast<FourByFourBoard*>(const_cast<bgf::Board<char>*>(boardPtr));
    if (!fb) return std::nullopt;

    auto moves = fb->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -1000000;
    bgf::Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        fb->update_board(m);
        int score = minimax(*fb, 0, 4, false);
        fb->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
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
                std::make_shared<FourByFourAIPlayer>(name, sym));
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return { make_p("Player 1 (X)", 'X'), make_p("Player 2 (O)", 'O') };
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter from_row from_col to_row to_col (0-3): ";
    if (!(std::cin >> fx >> fy >> tx >> ty)) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}