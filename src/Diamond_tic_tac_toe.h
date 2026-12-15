#pragma once

#include "BoardGame_Framework.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace bgf {

    class DiamondBoard : public Board<char> {
    public:
        static constexpr char BLANK = '.';      
        static constexpr char INVALID = ' ';    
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
    class DiamondAIPlayer : public Player<char> {
    private:
        int position_score(const DiamondBoard& b, int x, int y, char me) const;

    public:
        DiamondAIPlayer(std::string name, char symbol);

        std::optional<Move<char>> choose_move() override;
    };
    class DiamondUI : public ConsoleUI<char> {
    public:
        DiamondUI();

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };

}
