#include "Misere_XO.h"
#include <algorithm>
#include <iostream>
#include <limits>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereBoard::has_three_in_a_row(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) ||
            (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym)) {
            return true;
        }
    }
    return (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
           (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym);
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK || sym == BLANK) return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    if (n_moves > 0) --n_moves;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>&) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>&) const {
    return get_moves_count() == 9 && !has_three_in_a_row('X') && !has_three_in_a_row('O');
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

MisereAIPlayer::MisereAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char MisereAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int MisereAIPlayer::minimax(MisereBoard& b, int depth, bool is_ai_turn) const {
    char ai_sym = symbol;
    char opp_sym = opponent_symbol();

    if (!is_ai_turn && b.has_three_in_a_row(ai_sym)) return -100 + depth;
    if (is_ai_turn && b.has_three_in_a_row(opp_sym))  return  100 - depth;
    if (b.get_moves_count() == 9) return 0;

    char turn_sym = is_ai_turn ? ai_sym : opp_sym;
    auto moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) return 0;

    int best = is_ai_turn ? -1000 : 1000;
    for (const auto& m : moves) {
        b.update_board(m);
        int score = minimax(b, depth + 1, !is_ai_turn);
        b.undo_move(m);

        if (is_ai_turn) best = std::max(best, score);
        else            best = std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> MisereAIPlayer::choose_move() {
    auto* mb = dynamic_cast<MisereBoard*>(const_cast<bgf::Board<char>*>(boardPtr));
    if (!mb) return std::nullopt;

    auto moves = mb->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -10000;
    bgf::Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        mb->update_board(m);
        int score = minimax(*mb, 0, false);
        mb->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(1) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto make_p = [](const std::string& label, char sym) {
        std::string name;
        int choice = 1;
        std::cout << "Enter " << label << " name: ";
        std::getline(std::cin >> std::ws, name);
        std::cout << "Choose type (1. Human, 2. Random, 3. Smart AI): ";
        std::cin >> choice;
        if (choice == 2) {
            return std::static_pointer_cast<bgf::Player<char>>(
                std::make_shared<bgf::RandomPlayer<char>>(name, sym));
        }
        if (choice == 3) {
            return std::static_pointer_cast<bgf::Player<char>>(
                std::make_shared<MisereAIPlayer>(name, sym));
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return { make_p("Player 1 (X)", 'X'), make_p("Player 2 (O)", 'O') };
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol() << ") row col (0-2): ";
    int x = -1, y = -1;
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}