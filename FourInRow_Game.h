#pragma once
// Four-in-a-row (Individual game #2)
// 6 rows x 7 columns. The player chooses a column and the mark falls to the lowest empty cell.
// The first player with four marks in a line wins.
#include "BoardGame_Framework.h"
#include "GameUI.h"
#include "LookaheadAI.h"
#include <memory>
#include <vector>

class FourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool has_four(char symbol) const;

public:
    FourBoard();

    // Only the column (move.get_y()) is used. The board finds the row.
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourAI : public LookaheadPlayer {
public:
    FourAI(std::string name, char symbol) : LookaheadPlayer(name, symbol, 5) {}
};

class FourUI : public GameUI {
protected:
    std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol) override {
        return std::make_shared<FourAI>(name, symbol);
    }
public:
    FourUI() : GameUI('X', 'O') {}

    // The human types only the column
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")";
        int col = read_int(", enter column (0 to 6): ");
        return bgf::Move<char>(0, col, player.get_symbol());
    }
};
