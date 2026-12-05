#include "BoardGame_Framework.h"
#include <queue>
#include <utility>
#include <vector>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::queue<std::pair<int, int>> move_history; // Queue to track the order of moves for undo functionality

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

};

class game_2_UI : public bgf::ConsoleUI<char> {

public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;

};