#pragma once

#include "BoardGame_Framework.h"
#include <algorithm>

namespace bgf {

  
    class MisereBoard : public Board<char> {
    public:
        static constexpr char BLANK = ' ';

        MisereBoard();

        bool update_board(const Move<char>& move) override;
        bool undo_move(const Move<char>& move) override;

        bool has_line(char s) const;

        bool is_win(const Player<char>& player) const override;
        bool is_lose(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;

        std::unique_ptr<Board<char>> clone() const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;
    };

    class MisereAIPlayer : public Player<char> {
    private:
        int minimax(MisereBoard& b, char turn, char me, char opp, int depth) const;

    public:
        MisereAIPlayer(std::string name, char symbol);

        std::optional<Move<char>> choose_move() override;
    };


    class MisereUI : public ConsoleUI<char> {
    public:
        MisereUI();

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };

} 
