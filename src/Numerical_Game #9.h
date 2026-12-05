#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <optional>
#include <string>
#include <memory>
#include <vector>

class NumericalBoard : public bgf::Board<int> {
private:
    bool is_valid_number(int number) const;
    bool is_number_used(int number) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;

    // No lose condition: the framework provides a default implementation.
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    bool undo_move(const bgf::Move<int>& move) override;
    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
    private:
        bgf::PlayerType prompt_player_type(const std::string& label);
        
    public:
        NumericalConsoleUI();

        std::array<std::shared_ptr<bgf::Player<int>>, 2>
        setup_players() override;

        std::optional<bgf::Move<int>>
        get_human_move(const bgf::Player<int>& player) override;
};