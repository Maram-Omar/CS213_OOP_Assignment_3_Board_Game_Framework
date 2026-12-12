
#include "Pyramid_Game#8.h"
#include <iostream>
#include <memory>
#include <vector>
#include <sstream>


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

    if(!in_bounds(x,y)){
        return false;
    }

    // check if the position belongs to the Pyramid
    if((x == 0 && y != 2) || (x == 1 && (y < 1 || y > 3))){
        return false;
    }

    // check valid symbol
    if(move.get_symbol() != 'X' && move.get_symbol() != 'O'){
        return false;
    }

    // check if the cell contains the same symbol
    if(board[x][y] != move.get_symbol()){
        return false;
    }

    // prevent the move counter from becoming negative
    if(n_moves <= 0){
        return false;
    }

    board[x][y] = ' ';    // make cell empty
    n_moves--;
    return true;
}


std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}


std::vector<bgf::Move<char>> // return all valid moves
PyramidBoard::get_valid_moves(char symbol) const{

    std::vector<bgf::Move<char>> moves;

    // check valid symbol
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


//create human and another random player
std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players(){

    std::string name1;

    std::cout<<"Enter your name: "; // ask first player to enter name
    std::getline(std::cin>>std::ws,name1);

    //array consists of the 2 players
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players ={
        std::make_shared<bgf::Player<char>>(
            name1, 'X', bgf::PlayerType::HUMAN),

        std::make_shared<bgf::RandomPlayer<char>>(
            "Computer", 'O')
    };  // Human using X and random player using O

    return players;
}


std::optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(const bgf::Player<char>& player){

    int x;
    int y;
    std::string line;

    std::cout<<player.get_name()
             << " (" << player.get_symbol()
             << "), enter row and column: "; //ask player 1 to enter row and column

    // read the complete input line
    if(!std::getline(std::cin, line)){
        return std::nullopt;
    }

    // read the two coordinates from the line
    std::istringstream input(line);

    // check if both coordinates are integers
    if(!(input >> x >> y)){
        return std::nullopt;
    }

    // reject extra characters or extra numbers
    std::string extra;

    if(input >> extra){
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol()); // create player's move
}
