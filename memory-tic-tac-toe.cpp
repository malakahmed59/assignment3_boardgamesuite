#include "memory-tic-tac-toe.h"
#include <iostream>
#include <limits>

namespace mttt {


    MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, '.') {}

    bool MemoryBoard::has_line(char sym) const {
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) {
                return true;
            }
            if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) {
                return true;
            }
        }
        if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
            return true;
        }
        if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
            return true;
        }
        return false;
    }

    bool MemoryBoard::update_board(const bgf::Move<char>& move) {
        int r = move.get_x();
        int c = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(r, c)) return false;
        if (sym != 'X' && sym != 'O') return false;
        if (board[r][c] != empty_cell) return false;

        board[r][c] = sym;
        n_moves++;
        return true;
    }

    bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
        return has_line(player.get_symbol());
    }

    bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
        if (is_win(player)) return false;
        char other = (player.get_symbol() == 'X') ? 'O' : 'X';
        if (has_line(other)) return false;
        return n_moves == 9;
    }

    bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
        int r = move.get_x();
        int c = move.get_y();
        if (!in_bounds(r, c) || board[r][c] == empty_cell) return false;

        board[r][c] = empty_cell;
        n_moves--;
        return true;
    }

    std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
        auto copy = std::make_unique<MemoryBoard>();
        copy->board = this->board;
        copy->n_moves = this->n_moves;
        return copy;
    }

    std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == empty_cell) {
                    moves.push_back(bgf::Move<char>(i, j, symbol));
                }
            }
        }
        return moves;
    }

    std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
        std::vector<std::vector<char>> shown(3, std::vector<char>(3, empty_cell));
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != empty_cell) {
                    shown[i][j] = hidden_cell;
                }
            }
        }
        return shown;
    }



    SimpleMemoryAI::SimpleMemoryAI(std::string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

    bool SimpleMemoryAI::wins_on_grid(const std::vector<std::vector<char>>& g, char sym) const {
        for (int i = 0; i < 3; i++) {
            if (g[i][0] == sym && g[i][1] == sym && g[i][2] == sym) return true;
            if (g[0][i] == sym && g[1][i] == sym && g[2][i] == sym) return true;
        }
        if (g[0][0] == sym && g[1][1] == sym && g[2][2] == sym) return true;
        if (g[0][2] == sym && g[1][1] == sym && g[2][0] == sym) return true;
        return false;
    }

    std::optional<bgf::Move<char>> SimpleMemoryAI::choose_move() {
        const bgf::Board<char>* b = get_board_ptr();
        if (!b) return std::nullopt;

        auto grid = b->get_board_matrix();
        char me = get_symbol();
        char opp = (me == 'X') ? 'O' : 'X';


        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (grid[i][j] == '.') {
                    grid[i][j] = me;
                    bool win = wins_on_grid(grid, me);
                    grid[i][j] = '.';
                    if (win) return bgf::Move<char>(i, j, me);
                }
            }
        }


        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (grid[i][j] == '.') {
                    grid[i][j] = opp;
                    bool opp_win = wins_on_grid(grid, opp);
                    grid[i][j] = '.';
                    if (opp_win) return bgf::Move<char>(i, j, me);
                }
            }
        }


        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (grid[i][j] == '.') {
                    return bgf::Move<char>(i, j, me);
                }
            }
        }

        return std::nullopt;
    }


    MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::shared_ptr<bgf::Player<char>> MemoryConsoleUI::make_player(const std::string& label, char sym) {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<SimpleMemoryAI>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
        return {
            make_player("Player 1 (X)", 'X'),
            make_player("Player 2 (O)", 'O')
        };
    }

    std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int row = -1;
        int col = -1;
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << ") enter row and col (0 to 2): ";
        if (!(std::cin >> row >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(row, col, player.get_symbol());
    }
}
