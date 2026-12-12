#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    int player1_score = 0;
    int player2_score = 0;
    char player1_symbol = 'S';
    char player2_symbol = 'U';
    
    bool is_full() const;
    int count_sus_sequences(char symbol, int x, int y) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>>
    get_valid_moves(char symbol) const override;
};


class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};
