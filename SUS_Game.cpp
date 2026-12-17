#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>


SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}


int SUSBoard::count_sus() const {
    int count = 0;


    for (int i = 0; i < 3; ++i) {


        if (board[i][0] == 'S' &&
            board[i][1] == 'U' &&
            board[i][2] == 'S') {
            ++count;
        }


        if (board[0][i] == 'S' &&
            board[1][i] == 'U' &&
            board[2][i] == 'S') {
            ++count;
        }
    }


    if (board[0][0] == 'S' &&
        board[1][1] == 'U' &&
        board[2][2] == 'S') {
        ++count;
    }


    if (board[0][2] == 'S' &&
        board[1][1] == 'U' &&
        board[2][0] == 'S') {
        ++count;
    }

    return count;
}


bool SUSBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) ||
        board[x][y] != BLANK ||
        (sym != 'S' && sym != 'U')) {
        return false;
    }

    int old_count = count_sus();

    board[x][y] = sym;
    ++n_moves;

    int new_count = count_sus();
    int points = new_count - old_count;

    if (sym == 'S') {
        s_score += points;
    }
    else {
        u_score += points;
    }

    return true;
}


bool SUSBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != sym) {
        return false;
    }

    int old_count = count_sus();

    board[x][y] = BLANK;
    --n_moves;

    int new_count = count_sus();
    int points = old_count - new_count;

    if (sym == 'S') {
        s_score -= points;
    }
    else {
        u_score -= points;
    }

    return true;
}


int SUSBoard::get_score(char symbol) const {

    if (symbol == 'S')
        return s_score;

    if (symbol == 'U')
        return u_score;

    return 0;
}


bool SUSBoard::is_win(
    const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) > get_score(opponent);
}


bool SUSBoard::is_draw(
    const bgf::Player<char>& player) const {

    return n_moves == 9 && s_score == u_score;
}


std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {

    return std::make_unique<SUSBoard>(*this);
}


std::vector<bgf::Move<char>>
SUSBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {

            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}




SUSMinimaxPlayer::SUSMinimaxPlayer(
    std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}


int SUSMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing) const {

    bgf::Player<char> self_probe(
        this->name,
        this->symbol,
        bgf::PlayerType::AI
    );

    bgf::Player<char> opp_probe(
        "Opponent",
        opponent_symbol(),
        bgf::PlayerType::HUMAN
    );


    if (sim_board.is_win(self_probe) ||
        sim_board.is_win(opp_probe) ||
        sim_board.is_draw(self_probe)) {

        const SUSBoard* sus_board =
            dynamic_cast<const SUSBoard*>(&sim_board);

        if (!sus_board)
            return 0;


        return sus_board->get_score(this->symbol)
            - sus_board->get_score(opponent_symbol());
    }

    if (is_maximizing) {

        int best_score = std::numeric_limits<int>::min();

        for (const auto& move :
            sim_board.get_valid_moves(this->symbol)) {

            sim_board.update_board(move);

            int score = minimax(
                sim_board,
                depth + 1,
                false
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else {

        int best_score = std::numeric_limits<int>::max();

        for (const auto& move :
            sim_board.get_valid_moves(opponent_symbol())) {

            sim_board.update_board(move);

            int score = minimax(
                sim_board,
                depth + 1,
                true
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}


std::optional<bgf::Move<char>>
SUSMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board =
        board->clone();

    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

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



SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}



std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {

    char first_symbol;

    std::cout << "\nChoose your symbol (S or U): ";

    while (true) {
        std::cin >> first_symbol;

        first_symbol = static_cast<char>(
            std::toupper(static_cast<unsigned char>(first_symbol))
            );

        if (first_symbol == 'S' || first_symbol == 'U')
            break;

        std::cout << "Invalid choice! Choose S or U: ";
    }

    char second_symbol = (first_symbol == 'S') ? 'U' : 'S';

    auto create_player =
        [this](const std::string& label, char symbol)->
        std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {

        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>
                (name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>
                (name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>
                (name, symbol, bgf::PlayerType::HUMAN
                );
        }
        };

    return {
        create_player("Player 1", first_symbol),
        create_player("Player 2", second_symbol)
    };
}



std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    std::cout << "\n"
        << player.get_name()
        << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout <<
            "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(
        x, y, player.get_symbol()
    );
}
