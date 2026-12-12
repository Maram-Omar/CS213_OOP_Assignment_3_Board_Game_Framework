#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include <iostream>
#include <string>
#include <limits>
#include <random>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, ' ') {
}

bool SUSBoard::is_full() const {
    for (int i = 0; i < get_rows(); i++) {
        for (int j = 0; j < get_columns(); j++) {
            if (get_cell(i, j) == ' ') {
                return false;
            }
        }
    }
    return true;
}

int SUSBoard::count_sus_sequences(char symbol, int x, int y) const{

    if (get_cell(x, y) != symbol) {
        return 0;
    }
    int count = 0;

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int d = 0; d < 4; d++) {

        for (int offset = -2; offset <= 0; offset++) {

            int startX = x + offset * dx[d];
            int startY = y + offset * dy[d];

            int middleX = startX + dx[d];
            int middleY = startY + dy[d];

            int endX = startX + 2 * dx[d];
            int endY = startY + 2 * dy[d];

            if (in_bounds(startX, startY) &&
                in_bounds(middleX, middleY) &&
                in_bounds(endX, endY)) {

                if (get_cell(startX, startY) == 'S' &&
                    get_cell(middleX, middleY) == 'U' &&
                    get_cell(endX, endY) == 'S') {

                    count++;
                }
            }
        }
    }
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || get_cell(x, y) != ' ') {
        return false;
    }
    board[x][y] = symbol;
    n_moves++;
    int new_sequences = count_sus_sequences(symbol, x, y);
    if (symbol == player1_symbol) {
        player1_score += new_sequences;
    }
    else {
        player2_score += new_sequences;
    }
    return true;
}


bool SUSBoard::is_win(const bgf::Player<char>& player) const {

    if (!is_full()) {
        return false;
    }

    if (player.get_symbol() == player1_symbol) {
        return player1_score > player2_score;
    }

    if (player.get_symbol() == player2_symbol) {
        return player2_score > player1_score;
    }
    return false;
}


bool SUSBoard::is_lose(const bgf::Player<char>& player) const {

    if (!is_full()) {
        return false;
    }

    if (player.get_symbol() == player1_symbol) {
        return player1_score < player2_score;
    }

    if (player.get_symbol() == player2_symbol) {
        return player2_score < player1_score;
    }
    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {

    if (!is_full()) {
        return false;
    }
    return player1_score == player2_score;
}

std::vector<bgf::Move<char>>
SUSBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < get_rows(); i++) {
        for (int j = 0; j < get_columns(); j++) {

            if (get_cell(i, j) == ' ') {
                valid_moves.emplace_back(i, j, symbol);
            }
        }
    }
    return valid_moves;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; i++) {
        char symbol = (i == 0) ? 'S' : 'U';
        std::string name = prompt_player_name(
            i == 0 ? "Player 1" : "Player 2"
        );
        int choice;

        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "> ";
        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }
        if (choice == 1) {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }
    }
    return players;
}

std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column: ";

    while (!(std::cin >> x >> y)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Please enter two numbers: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
