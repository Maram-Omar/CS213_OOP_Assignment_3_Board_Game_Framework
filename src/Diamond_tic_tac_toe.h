#pragma once

#include "BoardGame_Framework.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace bgf {

    // ---------------------------------------------------------
    // Board: 25 playable cells arranged as a diamond inside a 7x7 frame
    //   row 0 : 1 cell    row 4 : 5 cells
    //   row 1 : 3 cells   row 5 : 3 cells
    //   row 2 : 5 cells   row 6 : 1 cell
    //   row 3 : 7 cells
    // Win: complete a line of 3 AND a line of 4 in different directions.
    // ---------------------------------------------------------
    class DiamondBoard : public Board<char> {
    public:
        static constexpr char BLANK = '.';      // playable empty cell
        static constexpr char INVALID = ' ';    // outside the diamond
        static constexpr int  SIZE = 7;
        static constexpr int  CENTER = 3;
        static constexpr int  TOTAL_CELLS = 25;

        DiamondBoard();

        static bool is_diamond_cell(int x, int y);

        bool update_board(const Move<char>& move) override;
        bool undo_move(const Move<char>& move) override;

        bool has_win(char s) const;

        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;

        std::unique_ptr<Board<char>> clone() const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;
    };

    // ---------------------------------------------------------
    // Smart AI: win now > block opponent's win > best position
    // ---------------------------------------------------------
    class DiamondAIPlayer : public Player<char> {
    private:
        int position_score(const DiamondBoard& b, int x, int y, char me) const;

    public:
        DiamondAIPlayer(std::string name, char symbol);

        std::optional<Move<char>> choose_move() override;
    };

    // ---------------------------------------------------------
    // Console UI
    // ---------------------------------------------------------
    class DiamondUI : public ConsoleUI<char> {
    public:
        DiamondUI();

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };

} // namespace bgf
