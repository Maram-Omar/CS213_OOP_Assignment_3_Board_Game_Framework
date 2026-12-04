#include "Infinity_Game.h"


// ==================== InfinityBoard ====================
InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    move_history.push({x, y}); // Track the move for removal later
    if (move_history.size() > 6){
        int oldest_x = move_history.front().first; // Get the coordinates of the oldest move
        int oldest_y = move_history.front().second; // Get the coordinates of the oldest move
        board[oldest_x][oldest_y] = BLANK;
        move_history.pop();
    }
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // Check rows and columns
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    // Check diagonals
    if ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s)) {
        return true;
    }
    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    // In Infinity Tic-Tac-Toe, a draw is not possible since the board can always be cleared.
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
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



