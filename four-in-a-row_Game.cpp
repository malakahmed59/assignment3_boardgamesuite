#include "four-in-a-row_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK)
{
}

bool FourInARowBoard::update_board(
    const bgf::Move<char>& move)
{
    int y = move.get_y();
    char sym = move.get_symbol();

    if (y < 0 || y >= columns || (sym != 'X' && sym != 'O'))
    {
        return false;
    }

    for (int x = rows - 1; x >= 0; --x)
    {
        if (board[x][y] == BLANK)
        {
            board[x][y] = sym;
            ++n_moves;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::undo_move(
    const bgf::Move<char>& move)
{
    int y = move.get_y();

    if (y < 0 || y >= columns)
    {
        return false;
    }

    for (int x = 0; x < rows; ++x)
    {
        if (board[x][y] != BLANK)
        {
            board[x][y] = BLANK;
            --n_moves;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_win(
    const bgf::Player<char>& player) const
{
    char s = player.get_symbol();

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == s)
            {
                if (j <= columns - 4 &&
                    board[i][j + 1] == s &&
                    board[i][j + 2] == s &&
                    board[i][j + 3] == s)
                {
                    return true;
                }

                if (i <= rows - 4 &&
                    board[i + 1][j] == s &&
                    board[i + 2][j] == s &&
                    board[i + 3][j] == s)
                {
                    return true;
                }

                if (i <= rows - 4 && j <= columns - 4 &&
                    board[i + 1][j + 1] == s &&
                    board[i + 2][j + 2] == s &&
                    board[i + 3][j + 3] == s)
                {
                    return true;
                }

                if (i >= 3 && j <= columns - 4 &&
                    board[i - 1][j + 1] == s &&
                    board[i - 2][j + 2] == s &&
                    board[i - 3][j + 3] == s)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(
    const bgf::Player<char>& player)
    const
{
    return n_moves == rows * columns && !is_win(player);
}

std::unique_ptr<bgf::Board<char>>
FourInARowBoard::clone() const
{
    return std::make_unique<FourInARowBoard>(*this);
}

std::optional<bgf::Move<char>>
FourInARowMinimaxPlayer::choose_move()
{
    const bgf::Board<char>* board =
        this->get_board_ptr();

    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board =
        board->clone();

    if (!sim_board)
        return std::nullopt;

    auto candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
        return std::nullopt;

    int best_score =
        std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move;

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& move : candidates)
    {
        if (!sim_board->update_board(move))
            continue;

        int score = minimax(
            *sim_board,
            1,
            alpha,
            beta,
            false);

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }

        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

FourInARowMinimaxPlayer::FourInARowMinimaxPlayer(
    std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

char FourInARowMinimaxPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}

int FourInARowMinimaxPlayer::evaluate_board(
    const bgf::Board<char>& sim_board) const
{
    const char AI = this->symbol;
    const char OPP = opponent_symbol();
    const char EMPTY = ' ';

    int score = 0;

    int rows = sim_board.get_rows();
    int cols = sim_board.get_columns();

    int center = cols / 2;

    for (int r = 0; r < rows; ++r)
    {
        if (sim_board.get_cell(r, center) == AI)
            score += 3;
    }

    auto evaluate_window = [&](int r, int c, int dr, int dc)
        {
            int ai_count = 0;
            int opp_count = 0;
            int empty_count = 0;

            for (int i = 0; i < 4; ++i)
            {
                char cell = sim_board.get_cell(
                    r + i * dr,
                    c + i * dc);

                if (cell == AI)
                    ++ai_count;

                else if (cell == OPP)
                    ++opp_count;

                else if (cell == EMPTY)
                    ++empty_count;
            }

            if (ai_count == 4)
                score += 100;

            else if (ai_count == 3 && empty_count == 1)
                score += 5;

            else if (ai_count == 2 && empty_count == 2)
                score += 2;

            if (opp_count == 3 && empty_count == 1)
                score -= 8;

            else if (opp_count == 2 && empty_count == 2)
                score -= 2;
        };

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c <= cols - 4; ++c)
        {
            evaluate_window(r, c, 0, 1);
        }
    }

    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            evaluate_window(r, c, 1, 0);
        }
    }

    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c <= cols - 4; ++c)
        {
            evaluate_window(r, c, 1, 1);
        }
    }

    for (int r = 3; r < rows; ++r)
    {
        for (int c = 0; c <= cols - 4; ++c)
        {
            evaluate_window(r, c, -1, 1);
        }
    }

    return score;
}

std::vector<bgf::Move<char>>
FourInARowBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    int order[] = { 3, 2, 4, 1, 5, 0, 6 };

    for (int col : order)
    {
        if (board[0][col] == BLANK)
        {
            moves.emplace_back(0, col, symbol);
        }
    }

    return moves;
}

int FourInARowMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    int alpha,
    int beta,
    bool is_maximizing) const
{
    bgf::Player<char> self_probe(
        this->name,
        this->symbol,
        bgf::PlayerType::AI);

    bgf::Player<char> opp_probe(
        "Opponent",
        opponent_symbol(),
        bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))
        return 100000 - depth;

    if (sim_board.is_win(opp_probe))
        return -100000 + depth;

    if (sim_board.is_draw(self_probe))
        return 0;

    if (depth >= 5)
        return evaluate_board(sim_board);

    if (is_maximizing)
    {
        int best_score =
            std::numeric_limits<int>::min();

        auto moves =
            sim_board.get_valid_moves(this->symbol);

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(
                sim_board,
                depth + 1,
                alpha,
                beta,
                false);

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);

            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
    else
    {
        int best_score =
            std::numeric_limits<int>::max();

        auto moves =
            sim_board.get_valid_moves(opponent_symbol());

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(
                sim_board,
                depth + 1,
                alpha,
                beta,
                true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);

            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
}

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(6)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players()
{
    auto create_player =
        [this](const std::string& label, char symbol) ->
        std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>
                (name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourInARowMinimaxPlayer>
                (name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>
                (name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O') };
}

std::optional<bgf::Move<char>>
FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int column;
    std::cout << player.get_name()
        << " (" << player.get_symbol() << "), enter column (0-6): ";
    while (!(std::cin >> column) || column < 0 || column > 6)
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter a column number between 0 and 6: ";
    }
    return bgf::Move<char>(0, column, player.get_symbol());
}
