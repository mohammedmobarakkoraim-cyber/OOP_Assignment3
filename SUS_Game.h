#pragma once
// SUS (Individual game #1)
// 3x3 board. Player 1 always plays 'S' and player 2 always plays 'U'.
// A player gets a point each time he makes S-U-S.
// When the board is full, the player with more points wins.
#include "BoardGame_Framework.h"
#include "GameUI.h"
#include "LookaheadAI.h"
#include <memory>
#include <vector>

class SusBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_s;                    // points of the 'S' player
    int score_u;                    // points of the 'U' player
    std::vector<int> points_history; // points of each move (for undo)

    int count_new_sus(int x, int y) const;

public:
    SusBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
};

class SusAI : public LookaheadPlayer {
protected:
    int evaluate(const bgf::Board<char>& board) const override;
public:
    SusAI(std::string name, char symbol) : LookaheadPlayer(name, symbol, 9) {}
};

class SusUI : public GameUI {
protected:
    std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol) override {
        return std::make_shared<SusAI>(name, symbol);
    }
public:
    SusUI() : GameUI('S', 'U') {}
};
