#include "Diamond_XO.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

namespace {
    bool in_diamond(int r, int c) {
        return std::abs(r - 2) + std::abs(c - 2) <= 2;
    }
}

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, WALL) {
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (in_diamond(r, c)) board[r][c] = BLANK;
        }
    }
}

int DiamondBoard::count_lines(char sym, int len) const {
    int cnt = 0;
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            for (int d = 0; d < 4; ++d) {
                bool ok = true;
                for (int k = 0; k < len; ++k) {
                    int nr = r + k * dr[d];
                    int nc = c + k * dc[d];
                    if (!in_bounds(nr, nc) || !in_diamond(nr, nc) || board[nr][nc] != sym) {
                        ok = false;
                        break;
                    }
                }
                if (ok) ++cnt;
            }
        }
    }
    return cnt;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || !in_diamond(x, y) || board[x][y] != BLANK || sym == BLANK) {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || !in_diamond(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    if (n_moves > 0) --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    // Needs a line of 3 AND a line of 4 in two different directions.
    // (A single line of 4 also contains lines of 3, so it must not count twice.)
    char sym = player.get_symbol();
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    bool has3[4] = {}, has4[4] = {};

    for (int d = 0; d < 4; ++d) {
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                int len = 0;
                for (int nr = r, nc = c;
                     in_bounds(nr, nc) && board[nr][nc] == sym;
                     nr += dirs[d][0], nc += dirs[d][1]) {
                    ++len;
                }
                if (len >= 3) has3[d] = true;
                if (len >= 4) has4[d] = true;
            }
        }
    }

    for (int a = 0; a < 4; ++a)
        for (int b = 0; b < 4; ++b)
            if (a != b && has4[a] && has3[b]) return true;
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return get_moves_count() == 13 && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (in_diamond(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

int DiamondBoard::evaluate(char ai_sym, char opp_sym) const {
    bgf::Player<char> ai_p("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("Opp", opp_sym, bgf::PlayerType::AI);

    if (is_win(ai_p))  return  1000;
    if (is_win(opp_p)) return -1000;

    int ai_score  = count_lines(ai_sym, 3) * 10 + count_lines(ai_sym, 4) * 40;
    int opp_score = count_lines(opp_sym, 3) * 10 + count_lines(opp_sym, 4) * 40;
    return ai_score - opp_score;
}

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char DiamondAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int DiamondAIPlayer::minimax(DiamondBoard& b, int depth, int max_depth, bool is_ai_turn) const {
    bgf::Player<char> ai_p("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("Opp", opponent_symbol(), bgf::PlayerType::AI);

    if (b.is_win(ai_p))  return  1000 - depth;
    if (b.is_win(opp_p)) return -1000 + depth;
    if (b.get_moves_count() == 13 || depth >= max_depth) {
        return b.evaluate(symbol, opponent_symbol());
    }

    char turn_sym = is_ai_turn ? symbol : opponent_symbol();
    auto moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) return b.evaluate(symbol, opponent_symbol());

    int best = is_ai_turn ? -100000 : 100000;
    for (const auto& m : moves) {
        b.update_board(m);
        int score = minimax(b, depth + 1, max_depth, !is_ai_turn);
        b.undo_move(m);

        if (is_ai_turn) best = std::max(best, score);
        else            best = std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    auto* db = dynamic_cast<DiamondBoard*>(const_cast<bgf::Board<char>*>(boardPtr));
    if (!db) return std::nullopt;

    auto moves = db->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -1000000;
    bgf::Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        db->update_board(m);
        int score = minimax(*db, 0, 4, false);
        db->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(1) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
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
                std::make_shared<DiamondAIPlayer>(name, sym));
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return { make_p("Player 1 (X)", 'X'), make_p("Player 2 (O)", 'O') };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol() << ") row col (0-4): ";
    int x = -1, y = -1;
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
