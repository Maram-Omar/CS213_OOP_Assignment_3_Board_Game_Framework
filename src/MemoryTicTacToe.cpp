#include "MemoryTicTacToe.h"
#include <iostream>
#include <limits>

// ==================== MemoryTicTacToeBoard ====================

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' '){};

bool MemoryBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x,y)){
         return false;
    }
    if(symbol != 'X' && symbol != 'O'){
        return false;
    }
    if(board[x][y] != ' '){
        return false;          //cell must be empty
    }
    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const{
    char symbol = player.get_symbol();

    //check all three rows
    for(int i = 0; i < 3; i++){
        if(board[i][0] == symbol && 
            board[i][1] == symbol && 
            board[i][2] == symbol){
            return true;
        }
    }
    //check all three columns
    for(int j = 0 ; j < 3; j++){
        if(board[0][j] == symbol && 
            board[1][j] == symbol && 
            board[2][j] == symbol){
            return true;
        }
    }
    //check one of diagonals
    if(board[0][0] == symbol && 
        board[1][1] == symbol && 
        board[2][2] == symbol){
        return true;
    }
    //check another diagonal
    if(board[0][2] == symbol && 
        board[1][1] == symbol && 
        board[2][0] == symbol){
        return true;
    }
    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const{
    if(n_moves == 9 && !is_win(player)){
        return true;
    }
    return false;
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const{
    std::vector<std::vector<char>> display = board; //make a copy of actual board

    for(int i = 0 ;i < 3; i++){
        for(int j = 0 ; j < 3 ;j++){
            if(display[i][j] != ' '){
                display[i][j] = '#'; //hide occupied cells using #
            }
        }
    }
    return display; //return hidden board
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const{

    std::vector<bgf::Move<char>> moves;
    for(int i = 0; i < 3; i++)  {
        for(int j = 0;j < 3 ;j++){
            if(board[i][j] == ' '){
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

// ==================== MemoryTicTacToeConsoleUI====================

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MemoryConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        int choice;
        std::cout << "Choose " << label << " type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }
        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << ", enter row and column (0-2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 ||
           y < 0 || y > 2) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter row and column (0-2): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}