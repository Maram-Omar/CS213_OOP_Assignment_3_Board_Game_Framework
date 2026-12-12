#include "Numerical_Game #9.h"
#include <iostream>
#include <limits>
#include <utility>
#include <memory>
#include <vector>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3,3,0) {}

bool NumericalBoard::is_valid_number(int number) const {
    return number >= 1 && number <= 9;
}

bool NumericalBoard::is_number_used(int number) const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == number) {
                return true;
            }
        }
    }
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0) {
        return false;
    }

    if (!is_valid_number(number) ||
        is_number_used(number) ||
        number % 2 != (n_moves % 2 == 0 ? 1 : 0)) {
        return false;
    }

    board[x][y] = number;
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 &&
            board[i][1] != 0 &&
            board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] != 0 &&
            board[1][j] != 0 &&
            board[2][j] != 0 &&
            board[0][j] + board[1][j] + board[2][j] == 15) {
            return true;
        }
    }

    // Check main diagonal
    if (board[0][0] != 0 &&
        board[1][1] != 0 &&
        board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    // Check secondary diagonal
    if (board[0][2] != 0 &&
        board[1][1] != 0 &&
        board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = 0;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;

    if (symbol != 1 && symbol != 2) {
        return moves;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == 0) {
                for (int number = 1; number <= 9; number++) {
                    if (number % 2 == symbol % 2 &&
                        !is_number_used(number)) {
                        moves.emplace_back(i, j, number);
                    }
                }
            }
        }
    }

    return moves;
}

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}


std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalConsoleUI::setup_players() 
{
    auto create_player = [this](const std::string& label, int symbol)
        -> std::shared_ptr<bgf::Player<int>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player 1 (Odd)", 1),
        create_player("Player 2 (Even)", 2)
    };
}


bgf::PlayerType NumericalConsoleUI::prompt_player_type(
    const std::string& label) {
    int choice;
    std::cout << "Choose " << label << " type:\n"
        << "1. Human\n"
        << "2. Random Computer\n> ";
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2)
        ? bgf::PlayerType::RANDOM
        : bgf::PlayerType::HUMAN;
}


std::optional<bgf::Move<int>>
NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {

    int x, y, number;
    while (true) {
        std::cout << "\n" << player.get_name()
            << ", enter row, column and number: ";
        if (!(std::cin >> x >> y >> number)) {
            std::cin.clear();
            std::cin.ignore(
                
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid input. Please enter numbers only.\n";
            continue;
        }
        // Check if the number was already used
        const bgf::Board<int>* currentBoard = player.get_board_ptr();
        bool used = false;
        if (currentBoard) {
            const auto& matrix = currentBoard->get_board_matrix();
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (matrix[i][j] == number) {
                        used = true;
                    }
                }
            }
        }
        if (used) {
            std::cout << "This number has already been used. "
                      << "Choose another number.\n";
            continue;
        }
        return bgf::Move<int>(x, y, number);
    }
}