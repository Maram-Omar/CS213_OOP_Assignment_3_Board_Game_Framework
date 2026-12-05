#include "NumericalTicTacToe.h"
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
