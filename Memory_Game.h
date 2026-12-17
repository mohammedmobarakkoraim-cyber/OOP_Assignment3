#pragma once
// Memory Tic-Tac-Toe (Group game #13)
// Marks are hidden when they are placed. The board keeps the real symbols;
// only get_display_matrix() hides them. At the end of the game the board is shown.
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class MemoryBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '#';

    bool has_line(char s) const; // does symbol s have three in a line?

public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // Hides the marks during the game and shows them at the end
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class MemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
