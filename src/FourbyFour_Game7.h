#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class FourbyFourBoard : public bgf::Board<char>{
    public:
        FourbyFourBoard();
        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

        bool has_player_token(int row, int col, char symbol) const;
};

class FourByFourUI : public bgf::ConsoleUI<char>{
    private:
        const FourbyFourBoard* board;

    public:
        FourByFourUI(const FourbyFourBoard* game_board);

        std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

        std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
