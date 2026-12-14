#include "FiveByFive_Game.h"
// ==================== FiveByFiveBoard ====================
FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5) {
    // Initialize the board with blank spaces
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            board[i][j] = BLANK;
        }
    }
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 24) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_three_in_a_row(char sym) const {
    int count = 0;

    // Check rows
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym) {
                ++count;
            }
        }
    }

    // Check columns
    for (int j = 0; j < 5; ++j) {
        for (int i = 0; i <= 2; ++i) {
            if (board[i][j] == sym && board[i + 1][j] == sym && board[i + 2][j] == sym) {
                ++count;
            }
        }
    }

    // Check diagonals
    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym) {
                ++count;
            }
            if (board[i][j + 2] == sym && board[i + 1][j + 1] == sym && board[i + 2][j] == sym) {
                ++count;
            }
        }
    }

    return count;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false; // Not enough moves for a win

    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';

    return count_three_in_a_row(s) > count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false; // Not enough moves for a loss

    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';

    return count_three_in_a_row(opp) > count_three_in_a_row(s);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    return count_three_in_a_row('X') == count_three_in_a_row('O') && n_moves >= 24;
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

// ==================== FiveByFiveConsoleUI ====================
FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0) ? "Player 1" : "Player 2";
        char symbol = (i == 0) ? 'X' : 'O';

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        }
        else if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }    
    }

    return players;
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
    while (!(std::cin >> x >> y) || x < 0 || x >= 5 || y < 0 || y >= 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two integers for row and column between 0 and 4: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
