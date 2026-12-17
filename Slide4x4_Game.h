#pragma once
// 4 x 4 Tic-Tac-Toe (Individual game #7)
// Each player has 4 tokens. A move slides one token to an empty cell next to it
// (up, down, left or right). The first player with 3 tokens in a line wins.
// The assignment has no draw rule, so we make it a draw after MAX_MOVES moves.
#include "BoardGame_Framework.h"
#include "GameUI.h"
#include "LookaheadAI.h"
#include <memory>
#include <vector>

class SlideBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int MAX_MOVES = 60;
    bool has_three(char symbol) const;

public:
    SlideBoard();

    // The move has an origin (from) and a target (x, y)
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class SlideAI : public LookaheadPlayer {
public:
    SlideAI(std::string name, char symbol) : LookaheadPlayer(name, symbol, 5) {}
};

class SlideUI : public GameUI {
protected:
    std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol) override {
        return std::make_shared<SlideAI>(name, symbol);
    }
public:
    SlideUI() : GameUI('X', 'O') {}

    // The human types the token cell, then the cell to move to
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";
        int fx = read_int("Move FROM row: ");
        int fy = read_int("Move FROM column: ");
        int tx = read_int("Move TO row: ");
        int ty = read_int("Move TO column: ");
        return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
    }
};
