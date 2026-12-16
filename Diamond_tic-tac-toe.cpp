#include "Diamond_tic-tac-toe.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
using namespace std;

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLOCKED) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c)) {
                board[r][c] = BLANK;
            }
        }
    }
}

bool DiamondBoard::is_diamond_cell(int r, int c) const {
    return in_bounds(r, c) && (abs(r - 2) + abs(c - 2) <= 2);
}

bool DiamondBoard::has_line_of_length(char sym, int target_len, int required_dir) const {
    static const int dr[4] = { 0, 1, 1, 1 };
    static const int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!is_diamond_cell(r, c) || board[r][c] != sym) continue;

            for (int dir = 0; dir < 4; ++dir) {
                if (required_dir != -1 && dir != required_dir) continue;

                int prev_r = r - dr[dir];
                int prev_c = c - dc[dir];
                if (is_diamond_cell(prev_r, prev_c) && board[prev_r][prev_c] == sym) {
                    continue;
                }

                int count = 0;
                int cr = r;
                int cc = c;
                while (is_diamond_cell(cr, cc) && board[cr][cc] == sym) {
                    ++count;
                    cr += dr[dir];
                    cc += dc[dir];
                }

                if (count >= target_len) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_diamond_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_diamond_cell(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    for (int d3 = 0; d3 < 4; ++d3) {
        if (!has_line_of_length(sym, 3, d3)) continue;
        for (int d4 = 0; d4 < 4; ++d4) {
            if (d3 == d4) continue;
            if (has_line_of_length(sym, 4, d4)) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= MAX_DIAMOND_MOVES && !is_win(player);
}

unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return make_unique<DiamondBoard>(*this);
}

vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(MAX_DIAMOND_MOVES - n_moves);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

DiamondSmartPlayer::DiamondSmartPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondSmartPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondSmartPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(ai_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(ai_probe) || depth >= MAX_DEPTH) return 0;

    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    } else {
        int best_score = numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

optional<bgf::Move<char>> DiamondSmartPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<DiamondSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter x and y (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}