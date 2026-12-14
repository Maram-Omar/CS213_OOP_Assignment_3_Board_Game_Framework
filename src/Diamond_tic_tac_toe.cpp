#include "Diamond_Tic_Tac_Toe.h"

namespace bgf {

    // =========================================================
    // DiamondBoard
    // =========================================================

    DiamondBoard::DiamondBoard() : Board<char>(SIZE, SIZE, INVALID) {
        for (int i = 0; i < SIZE; ++i)
            for (int j = 0; j < SIZE; ++j)
                if (is_diamond_cell(i, j))
                    board[i][j] = BLANK;
    }

    // A cell belongs to the diamond if its Manhattan distance from the center is <= 3
    bool DiamondBoard::is_diamond_cell(int x, int y) {
        return std::abs(x - CENTER) + std::abs(y - CENTER) <= CENTER;
    }

    bool DiamondBoard::update_board(const Move<char>& move) {
        int x = move.get_x(), y = move.get_y();
        // cells outside the diamond hold INVALID, so they fail the BLANK check too
        if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
        if (move.get_symbol() != 'X' && move.get_symbol() != 'O') return false;

        board[x][y] = move.get_symbol();
        ++n_moves;
        return true;
    }

    bool DiamondBoard::undo_move(const Move<char>& move) {
        int x = move.get_x(), y = move.get_y();
        if (!in_bounds(x, y) || !is_diamond_cell(x, y) || board[x][y] == BLANK) return false;

        board[x][y] = BLANK;
        --n_moves;
        return true;
    }

    // Win = a line of 3 and a line of 4 (same symbol) in DIFFERENT directions.
    // Two lines in different directions can share at most one cell, so that
    // part of the rule is automatic.
    bool DiamondBoard::has_win(char s) const {
        // directions: horizontal, vertical, diagonal, anti-diagonal
        static const int DR[4] = { 0, 1, 1, 1 };
        static const int DC[4] = { 1, 0, 1, -1 };

        bool has3[4] = { false, false, false, false };
        bool has4[4] = { false, false, false, false };

        for (int d = 0; d < 4; ++d) {
            for (int r = 0; r < SIZE; ++r) {
                for (int c = 0; c < SIZE; ++c) {
                    for (int len = 3; len <= 4; ++len) {
                        bool ok = true;
                        for (int k = 0; k < len; ++k) {
                            int nr = r + DR[d] * k;
                            int nc = c + DC[d] * k;
                            if (!in_bounds(nr, nc) || board[nr][nc] != s) { ok = false; break; }
                        }
                        if (ok) (len == 3 ? has3[d] : has4[d]) = true;
                    }
                }
            }
        }

        for (int a = 0; a < 4; ++a)
            for (int b = 0; b < 4; ++b)
                if (a != b && has3[a] && has4[b])
                    return true;
        return false;
    }

    bool DiamondBoard::is_win(const Player<char>& player) const {
        return has_win(player.get_symbol());
    }

    bool DiamondBoard::is_draw(const Player<char>& player) const {
        return n_moves == TOTAL_CELLS && !has_win(player.get_symbol());
    }

    std::unique_ptr<Board<char>> DiamondBoard::clone() const {
        return std::make_unique<DiamondBoard>(*this);
    }

    std::vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
        std::vector<Move<char>> moves;
        for (int i = 0; i < SIZE; ++i)
            for (int j = 0; j < SIZE; ++j)
                if (board[i][j] == BLANK)
                    moves.emplace_back(i, j, symbol);
        return moves;
    }

    // =========================================================
    // DiamondAIPlayer
    // =========================================================

    DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}

    // Prefer cells near the center and next to my own marks
    int DiamondAIPlayer::position_score(const DiamondBoard& b, int x, int y, char me) const {
        int score = 2 * (DiamondBoard::CENTER - (std::abs(x - DiamondBoard::CENTER)
                                               + std::abs(y - DiamondBoard::CENTER)) + DiamondBoard::CENTER);
        for (int dx = -1; dx <= 1; ++dx)
            for (int dy = -1; dy <= 1; ++dy) {
                if (dx == 0 && dy == 0) continue;
                int nx = x + dx, ny = y + dy;
                if (b.in_bounds(nx, ny) && b.get_cell(nx, ny) == me)
                    ++score;
            }
        return score;
    }

    std::optional<Move<char>> DiamondAIPlayer::choose_move() {
        const Board<char>* real = get_board_ptr();
        if (!real) return std::nullopt;

        auto cloned = real->clone();
        auto* b = dynamic_cast<DiamondBoard*>(cloned.get());
        if (!b) return std::nullopt;

        char me = symbol;
        char opp = (me == 'X') ? 'O' : 'X';

        std::optional<Move<char>> best_move;
        int best_score = std::numeric_limits<int>::min();

        for (const auto& m : b->get_valid_moves(me)) {
            b->update_board(m);

            int score;
            if (b->has_win(me)) {
                score = 100000;                       // winning move: take it
            }
            else if (b->get_n_moves() == DiamondBoard::TOTAL_CELLS) {
                score = 0;                            // board full: draw
            }
            else {
                // count the replies that would let the opponent win
                int opp_wins = 0;
                for (const auto& om : b->get_valid_moves(opp)) {
                    b->update_board(om);
                    if (b->has_win(opp)) ++opp_wins;
                    b->undo_move(om);
                }
                score = -1000 * opp_wins + position_score(*b, m.get_x(), m.get_y(), me);
            }

            b->undo_move(m);

            if (score > best_score) { best_score = score; best_move = m; }
        }
        return best_move;
    }

    // =========================================================
    // DiamondUI
    // =========================================================

    DiamondUI::DiamondUI() : ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<Player<char>>, 2> DiamondUI::setup_players() {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        const char symbols[2] = { 'X', 'O' };
        const char* labels[2] = { "Player 1 (X)", "Player 2 (O)" };

        for (int i = 0; i < 2; ++i) {
            std::string name = prompt_player_name(labels[i]);
            PlayerType type = prompt_player_type(labels[i]);

            if (type == PlayerType::RANDOM)
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            else if (type == PlayerType::AI)
                players[i] = std::make_shared<DiamondAIPlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        return players;
    }

    std::optional<Move<char>> DiamondUI::get_human_move(const Player<char>& player) {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << ") enter row and column (0-6): ";

        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return Move<char>(x, y, player.get_symbol());
    }

} // namespace bgf
