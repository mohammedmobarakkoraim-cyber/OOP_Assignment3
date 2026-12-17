#pragma once
// 5 x 5 Tic-Tac-Toe (Individual game #3)
// Players place marks for 24 moves (one cell stays empty).
// Each three-in-a-row is a point. The player with more points wins.
#include "BoardGame_Framework.h"
#include "GameUI.h"
#include "LookaheadAI.h"
#include <memory>
#include <vector>

class FiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int LAST_MOVE = 24;

public:
    FiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // how many three-in-a-rows this symbol has
    int count_threes(char symbol) const;
};

class FiveAI : public LookaheadPlayer {
protected:
    int evaluate(const bgf::Board<char>& board) const override;
public:
    FiveAI(std::string name, char symbol) : LookaheadPlayer(name, symbol, 2) {}
};

class FiveUI : public GameUI {
protected:
    std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol) override {
        return std::make_shared<FiveAI>(name, symbol);
    }
public:
    FiveUI() : GameUI('X', 'O') {}
};
