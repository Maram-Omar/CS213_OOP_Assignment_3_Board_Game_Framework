#include "Misere_Tic_Tac_Toe.h"
#include <array>
#include <optional>
#include <string>
#include <memory>
#include <vector>

namespace bgf {

    MisereBoard::MisereBoard() : Board<char>(3, 3, BLANK) {}

    bool MisereBoard::update_board(const Move<char>& move) {
        int x = move.get_x(), y = move.get_y();
        if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
        if (move.get_symbol() != 'X' && move.get_symbol() != 'O') return false;

        board[x][y] = move.get_symbol();
        ++n_moves;
        return true;
    }

    bool MisereBoard::undo_move(const Move<char>& move) {
        int x = move.get_x(), y = move.get_y();
        if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

        board[x][y] = BLANK;
        --n_moves;
        return true;
    }
    bool MisereBoard::has_line(char s) const {
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true; // row
            if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true; // column
        }
        if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
        if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
        return false;
    }

    bool MisereBoard::is_win(const Player<char>&) const {
        return false;
    }
    bool MisereBoard::is_lose(const Player<char>& player) const {
        return has_line(player.get_symbol());
    }

    bool MisereBoard::is_draw(const Player<char>& player) const {
        return n_moves == 9 && !has_line(player.get_symbol());
    }

    std::unique_ptr<Board<char>> MisereBoard::clone() const {
        return std::make_unique<MisereBoard>(*this);
    }

    std::vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {
        std::vector<Move<char>> moves;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == BLANK)
                    moves.emplace_back(i, j, symbol);
        return moves;
    }

    MisereAIPlayer::MisereAIPlayer(std::string name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}
    int MisereAIPlayer::minimax(MisereBoard& b, char turn, char me, char opp, int depth) const {
        bool maximizing = (turn == me);
        int best = maximizing ? -1000 : 1000;
        char next = (turn == me) ? opp : me;

        for (const auto& m : b.get_valid_moves(turn)) {
            b.update_board(m);

            int val;
            if (b.has_line(turn))
                val = maximizing ? -(10 - depth) : (10 - depth); 
            else if (b.get_n_moves() == 9)
                val = 0;                                        
            else
                val = minimax(b, next, me, opp, depth + 1);

            b.undo_move(m);

            best = maximizing ? std::max(best, val) : std::min(best, val);
        }
        return best;
    }

    std::optional<Move<char>> MisereAIPlayer::choose_move() {
        const Board<char>* real = get_board_ptr();
        if (!real) return std::nullopt;

        auto cloned = real->clone();
        auto* b = dynamic_cast<MisereBoard*>(cloned.get());
        if (!b) return std::nullopt;

        char me = symbol;
        char opp = (me == 'X') ? 'O' : 'X';

        std::optional<Move<char>> best_move;
        int best_val = -1000;

        for (const auto& m : b->get_valid_moves(me)) {
            b->update_board(m);

            int val;
            if (b->has_line(me))             val = -10;
            else if (b->get_n_moves() == 9)  val = 0;
            else                             val = minimax(*b, opp, me, opp, 1);

            b->undo_move(m);

            if (val > best_val) { best_val = val; best_move = m; }
        }
        return best_move;
    }
    MisereUI::MisereUI() : ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<Player<char>>, 2> MisereUI::setup_players() {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        const char symbols[2] = { 'X', 'O' };
        const char* labels[2] = { "Player 1 (X)", "Player 2 (O)" };

        for (int i = 0; i < 2; ++i) {
            std::string name = prompt_player_name(labels[i]);
            PlayerType type = prompt_player_type(labels[i]);

            if (type == PlayerType::RANDOM)
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            else if (type == PlayerType::AI)
                players[i] = std::make_shared<MisereAIPlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        return players;
    }

    std::optional<Move<char>> MisereUI::get_human_move(const Player<char>& player) {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << ") enter row and column (0-2): ";

        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return Move<char>(x, y, player.get_symbol());
    }

} 


