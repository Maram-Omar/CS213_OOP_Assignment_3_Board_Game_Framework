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

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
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

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

// ==================== FiveByFiveMinimax ====================
FiveByFiveMinimax::FiveByFiveMinimax(std::string name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char FiveByFiveMinimax::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveMinimax::evaluate(const bgf::Board<char>& sim_board) const {
    const auto& grid = sim_board.get_board_matrix();
    char ai = this->symbol;
    char opp_sym = opponent_symbol();
    
    auto score_window = [&](char a, char b, char c) -> int {
        int ai_cnt = (a == ai) + (b == ai) + (c == ai);
        int opp_cnt = (a == opp_sym) + (b == opp_sym) + (c == opp_sym);
        int blank_cnt = (a == ' ') + (b == ' ') + (c == ' ');

        if (ai_cnt == 3) return 10;
        if (opp_cnt == 3) return -10;
        if (ai_cnt == 2 && blank_cnt == 1) return 2;
        if (opp_cnt == 2 && blank_cnt == 1) return -2;
        return 0;
    };

    int score = 0;

    // 1. Horizontal windows (15)
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            score += score_window(grid[r][c], grid[r][c + 1], grid[r][c + 2]);
        }
    }

    // 2. Vertical windows (15)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c < 5; ++c) {
            score += score_window(grid[r][c], grid[r + 1][c], grid[r + 2][c]);
        }
    }

    // 3. Main diagonals '\' (9) and Anti-diagonals '/' (9)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            score += score_window(grid[r][c], grid[r + 1][c + 1], grid[r + 2][c + 2]);
            score += score_window(grid[r][c + 2], grid[r + 1][c + 1], grid[r + 2][c]);
        }
    }

    // 4. Small bonus for controlling the inner 3x3 center cells
    for (int r = 1; r <= 3; ++r) {
        for (int c = 1; c <= 3; ++c) {
            if (grid[r][c] == ai) score += 1;
            else if (grid[r][c] == opp_sym) score -= 1;
        }
    }

    return score;
}

int FiveByFiveMinimax::minimax(bgf::Board<char>& sim_board, int depth, int max_depth, bool is_maximizing, int alpha, int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
    
    if (sim_board.game_is_over(self_probe)) {
        if (sim_board.is_win(self_probe))  return 1000 + evaluate(sim_board) - depth;
        if (sim_board.is_win(opp_probe)) return -1000 + evaluate(sim_board) + depth;
        return 0; // Draw
    }

    if (depth >= max_depth) {
        return evaluate(sim_board);
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, max_depth, false, alpha, beta));
            sim_board.undo_move(move);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break; // Beta cut-off
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, max_depth, true, alpha, beta));
            sim_board.undo_move(move);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break; // Alpha cut-off
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FiveByFiveMinimax::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    // Look 3 moves ahead early/mid game (fast), 5 moves ahead late game (accurate)
    int max_depth = (sim_board->get_n_moves() >= 16) ? 5 : 3;

    int best_score = std::numeric_limits<int>::min();
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, max_depth, false, alpha, beta);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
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
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<FiveByFiveMinimax>(name, symbol);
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
