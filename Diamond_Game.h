#pragma once
// Diamond Tic-Tac-Toe (Individual game #6)
// The board is 5x5 but only 13 cells are used (they make a diamond).
// A player wins with a line of 3 AND a line of 4 in two different directions.
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class DiamondBoard : public bgf::Board<char> {
private:
    // true if the cell (r, c) is inside the diamond
    bool is_inside(int r, int c) const;
    // true if this symbol has a line of 3 and a line of 4
    bool has_win(char symbol) const;

public:
    static constexpr char BLANK = ' ';    // empty cell
    static constexpr char OUTSIDE = '#';  // cell outside the diamond
    static constexpr int TOTAL_CELLS = 13;

    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Smart AI: minimax that looks a few moves ahead
class DiamondMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 5; // how many moves the AI looks ahead

    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    DiamondMinimaxPlayer(std::string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> choose_move() override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
