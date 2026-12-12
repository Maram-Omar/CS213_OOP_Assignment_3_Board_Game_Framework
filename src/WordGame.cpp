#include "WordGame.h"

// ==================== WordBoard ====================
WordBoard::WordBoard() : bgf::Board<char>(3, 3, BLANK) {
    dictionary = std::make_shared<std::unordered_set<std::string>>();
    // Load dictionary from a file or initialize it here
    std::ifstream fin("dic.txt");
    std::string word;
    while (fin >> word) {    
        dictionary->insert(word);
    }
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(static_cast<unsigned char>(sym))) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::has_valid_word() const {
    for (int i = 0; i < rows; ++i) {
        std::string row_word;
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) {
                row_word += board[i][j];
            }
            else {
                row_word.clear();
                break;
            }
        }
        if (!row_word.empty() && dictionary->count(row_word) > 0) {
            return true;
        }
    }

    for (int j = 0; j < columns; ++j) {
        std::string col_word;
        for (int i = 0; i < rows; ++i) {
            if (board[i][j] != BLANK) {
                col_word += board[i][j];
            }
            else {
                col_word.clear();
                break;
            }
        }
        if (!col_word.empty() && dictionary->count(col_word) > 0) {
            return true;
        }
    }
    
    std::string diag1_word;
    diag1_word += board[0][0];
    diag1_word += board[1][1];
    diag1_word += board[2][2];
    if (dictionary->count(diag1_word) > 0) return true;
    else {
        std::string diag2_word;
        diag2_word += board[0][2];
        diag2_word += board[1][1];
        diag2_word += board[2][0];
        if (dictionary->count(diag2_word) > 0) return true;
    }
    return false;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    return has_valid_word();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return !has_valid_word() && n_moves == 9;
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    valid_moves.push_back(bgf::Move<char>(i, j, ch));
                }
            }
        }
    }
    return valid_moves;
}

// ==================== WordConsoleAI ====================

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3){}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0) ? "Player 1" : "Player 2";

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, ' ', type);
        }
        else if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, ' ');
        }
    }

    return players;
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y; char ch;
    std::cout << player.get_name() << " enter your move (row and column) and character: ";
    while (!(std::cin >> x >> y >> ch) || x < 0 || x >= 3 || y < 0 || y >=3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two integers for row and column between 0 and 2 and 1 character: ";
    }
    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return bgf::Move<char>(x, y, ch);
}
