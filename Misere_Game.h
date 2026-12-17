#pragma once
// Misere Tic-Tac-Toe (Individual game #5)
// Opposite of X-O: the player who makes three of his OWN marks in a line LOSES.
// If the board is full and nobody made a line, it is a draw.
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class MisereBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool has_line(char s) const; // does symbol s have three in a line?

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    // Nobody wins by making a line, so is_win is always false.
    bool is_win(const bgf::Player<char>& player) const override;
    // If is_lose is true, the engine says the OPPONENT wins.
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Smart AI: minimax on a copy of the board. It tries NOT to make a line.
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
