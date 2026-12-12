#include "FourInARow_Game.h"
#include "BoardGame_Framework.h"
#include <iostream>
#include <limits>
#include <algorithm>

// ==================== FourInARowBoard ====================

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int column = move.get_x();
    char symbol = move.get_symbol();

    if (column < 0 || column >= columns) {
        return false;
    }
    if (symbol != 'X' && symbol != 'O') {
        return false;
    }
    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][column] == BLANK) {
            board[row][column] = symbol;
            ++n_moves;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(
    const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {

            if (board[row][col] != symbol) {
                continue;
            }
            for (int d = 0; d < 4; ++d) {
                bool win = true;
                for (int k = 1; k < 4; ++k) {
                    int nextRow = row + k * dx[d];
                    int nextCol = col + k * dy[d];

                    if (!in_bounds(nextRow, nextCol) ||
                        board[nextRow][nextCol] != symbol) {
                        win = false;
                        break;
                    }
                }
                if (win) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_draw(
    const bgf::Player<char>& player) const {

    return n_moves == rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>>
FourInARowBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int col = 0; col < columns; ++col) {

        if (board[0][col] == BLANK) {
            moves.emplace_back(col, 0, symbol);
        }
    }

    return moves;
}

// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players() {

    auto create_player = [&](std::string label, char symbol) {
        std::string name = prompt_player_name(label);
        int choice;
        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n> ";
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }
        if (choice == 2) {
            return std::shared_ptr<bgf::Player<char>>(
                std::make_shared<bgf::RandomPlayer<char>>(name, symbol)
            );
        }
        return std::shared_ptr<bgf::Player<char>>(
            std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            )
        );
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
FourInARowConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int column;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), choose a column (0-6): ";

    while (true) {

        if (!(std::cin >> column)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid input. Please enter a number: ";
            continue;
        }
        if (column < 0 || column >= 7) {

            std::cout << "Invalid column. Choose between 0 and 6: ";
            continue;
        }
        break;
    }
    return bgf::Move<char>(
        column, 0, player.get_symbol()
    );
}
