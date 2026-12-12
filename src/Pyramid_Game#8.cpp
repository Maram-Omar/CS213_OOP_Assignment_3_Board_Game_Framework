
#include "Pyramid_Game#8.h"
#include <iostream>
#include <memory>
#include <vector>
#include <sstream>
#include <limits>

PyramidBoard::PyramidBoard(): bgf::Board<char>(3, 5, ' '){}

bool PyramidBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol(); // x or o

    if(!in_bounds(x,y)){
        return false;
    }
    if((x == 0 && y != 2 )|| (x == 1 && (y < 1 || y > 3))){
        return false;   //check suitable cells
    }
    if(board[x][y] != ' '){
        return false;  // check if cell is empty or occupied
    }
    if (symbol != 'X' && symbol != 'O'){
        return false;   //check valid inputs from player
    }

    board[x][y] = symbol; //place symbol on board
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const{
    char symbol = player.get_symbol();

    //check middle column
    if (board[0][2] == symbol &&
        board[1][2] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    //check middle row
    if(board[1][1] == symbol &&
       board[1][2] == symbol &&
       board[1][3] == symbol){
        return true;
    }

    //check first first 3 cells in bottom row
    if(board[2][0] == symbol &&
       board[2][1] == symbol &&
       board[2][2] == symbol){
        return true;
    }

    //check middle 3 rows in bottom cells
    if(board[2][1] == symbol &&
       board[2][2] == symbol &&
       board[2][3] == symbol){
        return true;
    }

    //check last three cells in bottom row
    if(board[2][2] == symbol &&
       board[2][3] == symbol &&
       board[2][4] == symbol){
        return true;
    }

    //check right diagonal
    if(board[0][2] == symbol &&
       board[1][3] == symbol &&
       board[2][4] == symbol){
        return true;
    }

    // check left diagonal
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol){
        return true;
    }

    return false; // no win condition has been found
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const{
    return n_moves >= 9; // if all 9 cells got occupied and no winner
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x,y)){
        return false;
    }

    if((x == 0 && y != 2) || (x == 1 && (y < 1 || y > 3))){
        return false; // check suitable cells
    }

    if(symbol != 'X' && symbol != 'O'){
        return false;
    }

    if(board[x][y] != symbol){
        return false; // check if cell contains the same symbol
    }

    if(n_moves <= 0){
        return false;
    }

    board[x][y] = ' '; // make cell empty
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

// return all valid moves
std::vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    if(symbol != 'X' && symbol != 'O'){
        return moves;
    }

    for(int i = 0 ;i < rows ; i++){
        for(int j = 0 ; j < columns ; j++){

            // ignore cells outside pyramid
            if((i == 0 && j != 2) || (i == 1 && (j < 1 || j > 3))){
                continue;
            }

            if(board[i][j] == ' '){ //valid move
                moves.push_back(bgf::Move<char>(i, j, symbol)); // add a valid move to the vector
            }
        }
    }

    return moves;
}

PyramidConsoleUI::PyramidConsoleUI():bgf::ConsoleUI<char>(3){}

//create human and random players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players(){

    std::string name1;
    std::string name2;
    int choice1;
    int choice2;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::cout << "\nChoose Player 1:\n";
    std::cout << "1. Human\n";
    std::cout << "2. Random Computer\n";
    std::cout << "Your choice: ";

    while (true) {
        if (std::cin >> choice1 && (choice1 == 1 || choice1 == 2)) {
            break;
        }

        std::cout << "Invalid choice. Enter 1 or 2: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice1 == 1) {
        std::cout << "Enter first player's name: ";
        std::getline(std::cin, name1);

        players[0] = std::make_shared<bgf::Player<char>>(
            name1, 'X', bgf::PlayerType::HUMAN);
    }
    else {
        players[0] = std::make_shared<bgf::RandomPlayer<char>>(
            "Random Computer 1", 'X');
    }

    std::cout << "\nChoose Player 2:\n";
    std::cout << "1. Human\n";
    std::cout << "2. Random Computer\n";
    std::cout << "Your choice: ";

    while (true) {
        if (std::cin >> choice2 && (choice2 == 1 || choice2 == 2)) {
            break;
        }

        std::cout << "Invalid choice. Enter 1 or 2: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice2 == 1) {
        std::cout << "Enter second player's name: ";
        std::getline(std::cin, name2);

        players[1] = std::make_shared<bgf::Player<char>>(
            name2, 'O', bgf::PlayerType::HUMAN);
    }
    else {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>(
            "Random Computer 2", 'O');
    }

    return players;
}

std::optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(const bgf::Player<char>& player){
    int x;
    int y;
    std::string line;

    while(true){

        std::cout << player.get_name()
                  << " (" << player.get_symbol()
                  << "), enter row and column: ";

        if(!std::getline(std::cin, line)){
            return std::nullopt;
        }

        std::istringstream input(line);

        if(!(input >> x >> y)){
            std::cout << "Invalid input. Please enter two numbers (row and column).\n";
            continue;
        }

        std::string extra;

        if(input >> extra){
            std::cout << "Invalid input. Please enter only two numbers.\n";
            continue;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
}
