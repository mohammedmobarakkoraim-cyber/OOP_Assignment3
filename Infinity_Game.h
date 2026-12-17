#pragma once
// Infinity Tic-Tac-Toe (Group game #11)
// 3x3 board. After 6 moves, each new move removes the OLDEST mark,
// so the board never has more than 6 marks. The game ends only when
// a player gets three in a row, so there is no draw.
#include "BoardGame_Framework.h"
#include "GameUI.h"
#include <deque>
#include <memory>
#include <vector>

// One mark on the board
struct Mark {
    int x;
    int y;
    char symbol;
};

// What one move did (used to undo it)
struct MoveRecord {
    Mark removed;        // the mark that was removed
    bool has_removed;
    char old_winner;     // the winner before the move
};

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::deque<Mark> marks;            // marks on the board (the oldest is first)
    std::vector<MoveRecord> history;   // one record per move (for undo)
    char winner;                       // ' ' means nobody won yet

    bool has_line(char symbol) const;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityUI : public GameUI {
public:
    InfinityUI() : GameUI('X', 'O') {}
};
