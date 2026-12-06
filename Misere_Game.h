#pragma once
// Misere Tic-Tac-Toe (Individual game #5)
// Inverse X-O: a player who completes three of his OWN marks in a line LOSES.
// If the board fills with nobody completing a line, the game is a draw.
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class MisereBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool has_line(char s) const; // three of symbol s in a row/column/diagonal?

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    // Nobody "wins" by making a line in Misere, so is_win is always false.
    bool is_win(const bgf::Player<char>& player) const override;
    // The engine calls is_lose(active) and then declares the OPPONENT the winner.
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Smart AI (bonus): minimax on a cloned board. It tries to AVOID making a line.
class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const { return symbol == 'X' ? 'O' : 'X'; }
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    MisereMinimaxPlayer(std::string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}
    std::optional<bgf::Move<char>> choose_move() override;
};

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
