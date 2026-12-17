#pragma once
// Numerical Tic-Tac-Toe (Group game #9)
// Player 1 uses odd numbers (1,3,5,7,9) and Player 2 uses even numbers (2,4,6,8).
// A player wins when a line of three numbers adds up to 15.
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;

    bool line_sums_to_15() const;   // is there a line with sum 15?
    bool number_used(int n) const;  // is number n already used?

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    // Prints empty cells as spaces (not 0)
    void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
