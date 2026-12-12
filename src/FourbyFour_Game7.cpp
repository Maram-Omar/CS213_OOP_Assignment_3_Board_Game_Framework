
#include "FourbyFour_Game7.h"
#include <iostream>
#include <limits>
#include <memory>
#include <vector>
#include <sstream>

FourbyFourBoard::FourbyFourBoard() : bgf::Board<char>(4, 4, ' '){

    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourbyFourBoard::has_player_token(int row, int col, char symbol) const {
    return row >= 0 && row < 4 &&
           col >= 0 && col < 4 &&
           board[row][col] == symbol;
}

bool FourbyFourBoard::update_board(const bgf::Move<char>& move){
    if(!move.has_origin()){
        // invalid move when original position is missing
        return false;
    }

    int x = move.get_x();
    int y = move.get_y();

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();

    char symbol = move.get_symbol();

    if(symbol != 'X' && symbol != 'O' ){
        // invalid move when invalid player symbol
        return false;
    }

    if (x < 0 || x >= 4 || y < 0 || y >= 4 ||
        from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4) {
        // invalid move if original or destination position is outside the board
        return false;
    }

    if (board[from_x][from_y] != symbol){
        // invalid move if original position is empty or taking symbol of opponent
        return false;
    }

    if (board[x][y] != ' '){
        // invalid move if destination is occupied
        return false;
    }

    int row_difference = x - from_x;
    int column_difference = y - from_y;

    if (!((row_difference == 0 && (column_difference == 1 || column_difference == -1)) ||
          (column_difference == 0 && (row_difference == 1 || row_difference == -1)))){
        // invalid move if diagonal movement, jumping, or staying in the same position
        return false;
    }

    board[x][y] = symbol;
    board[from_x][from_y] = ' ';
    n_moves++;

    return true;
}

bool FourbyFourBoard::is_win(const bgf::Player<char>& player) const{
    char symbol = player.get_symbol();

    if (symbol != 'X' && symbol != 'O'){
        return false;
    }

    int dx[] = {0,1,1,1};
    int dy[] = {1,0,1,-1};

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            if(board[i][j] != symbol){
                continue;
            }

            for(int d = 0; d < 4; d++){
                int count = 1;

                for(int step = 1; step < 3; step++){
                    int new_x = i + dx[d] * step;
                    int new_y = j + dy[d] * step;

                    if(new_x < 0 || new_x >= 4 || new_y < 0 || new_y >= 4){
                        break;
                    }

                    if(board[new_x][new_y] == symbol){
                        count++;
                    }
                    else{
                        break;
                    }
                }

                if (count == 3){
                    return true;
                }
            }
        }
    }

    return false;
}

bool FourbyFourBoard::is_draw(const bgf::Player<char>& player) const{
    return n_moves >= 50;
}

std::vector<bgf::Move<char>> FourbyFourBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    if (symbol != 'X' && symbol != 'O') {
        // invalid move request if invalid player symbol
        return moves;
    }

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            if(board[i][j] == symbol){
                for (int d = 0; d < 4; d++){
                    int new_x = i + dx[d];
                    int new_y = j + dy[d];

                    if (new_x >= 0 && new_x < 4 &&
                        new_y >= 0 && new_y < 4) {

                        if(board[new_x][new_y] == ' '){
                            moves.push_back(
                                bgf::Move<char>(new_x, new_y, symbol, i, j));
                        }
                    }
                }
            }
        }
    }

    return moves;
}


// Create 2 kinds of players Human and Random.
FourByFourUI::FourByFourUI(const FourbyFourBoard* game_board)
    : bgf::ConsoleUI<char>(3), board(game_board) {}


std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        char symbol = (i == 0) ? 'X' : 'O';

        std::cout << "\nChoose Player " << i + 1 << ":\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";

        int choice;

        while (true) {
            std::cout << "Your choice: ";

            if (std::cin >> choice && (choice == 1 || choice == 2)) {
                break;
            }

            // invalid input if choice is not 1 or 2, or is not an integer
            std::cout << "Invalid choice. Please enter 1 or 2.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        if (choice == 1) {
            std::string name = prompt_player_name("Player " + std::to_string(i + 1));

            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                "Random Computer " + std::to_string(i + 1), symbol
            );
        }
    }

    return players;
}


// Ask the human player to enter their move.
std::optional<bgf::Move<char>>
FourByFourUI::get_human_move(const bgf::Player<char>& player) {

    int from_x;
    int from_y;

    int x;
    int y;

    std::string line;

    while (true) {

        std::cout << player.get_name() << " (" << player.get_symbol() << ")\n";

        std::cout << "Enter the original row and column: ";

        if (!std::getline(std::cin >> std::ws, line)) {
            return std::nullopt;
        }

        std::istringstream input(line);

        if (!(input >> from_x >> from_y)) {
            // invalid input original position does not contain two integers
            std::cout << "Invalid input. Please enter two numbers.\n";
            continue;
        }

        std::string extra;

        if (input >> extra) {
            // invalid input extra values entered for original position
            std::cout << "Invalid input. Please enter only two numbers.\n";
            continue;
        }

        if (from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4) {
            // invalid input original coordinates are outside the board
            std::cout << "Invalid input. Coordinates must be between 0 and 3.\n";
            continue;
        }

        if (!board->has_player_token(from_x, from_y, player.get_symbol())) {
            // invalid input: selected position does not contain the player's token
            std::cout << "Invalid input. This position does not contain your token.\n";
            continue;
        }

        std::cout << "Enter the destination row and column: ";

        if (!std::getline(std::cin, line)) {
            return std::nullopt;
        }

        std::istringstream destination(line);

        if (!(destination >> x >> y)) {
            // invalid input destination does not contain two integers
            std::cout << "Invalid input. Please enter two numbers.\n";
            continue;
        }

        if (destination >> extra) {
            // invalid input extra values entered for destination
            std::cout << "Invalid input. Please enter only two numbers.\n";
            continue;
        }

        return bgf::Move<char>(x, y, player.get_symbol(), from_x, from_y);
    }
}
