#pragma once
// Pyramid Tic-Tac-Toe (Individual game #8)
// The pyramid has 1 cell on top, 3 in the middle and 5 at the bottom.
// It is stored in a 3 x 5 grid. The cells outside the pyramid hold '#'.
// The first player with three marks in a line wins.
#include "BoardGame_Framework.h"
#include "GameUI.h"
#include "LookaheadAI.h"
#include <memory>
#include <vector>

class PyramidBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool has_line(char symbol) const;

public:
    static constexpr char OUTSIDE = '#';

    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidAI : public LookaheadPlayer {
public:
    // only 9 cells, so the AI can see the whole game
    PyramidAI(std::string name, char symbol) : LookaheadPlayer(name, symbol, 9) {}
};

class PyramidUI : public GameUI {
protected:
    std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol) override {
        return std::make_shared<PyramidAI>(name, symbol);
    }
public:
    PyramidUI() : GameUI('X', 'O') {}

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override {
        std::cout << "\n     ";
        for (int j = 0; j < 5; j++) std::cout << " " << j << "  ";
        std::cout << "\n";
        for (int i = 0; i < 3; i++) {
            std::cout << "  " << i << "  ";
            for (int j = 0; j < 5; j++) {
                if (matrix[i][j] == PyramidBoard::OUTSIDE) std::cout << "    ";
                else if (matrix[i][j] == ' ') std::cout << "[.] ";
                else std::cout << "[" << matrix[i][j] << "] ";
            }
            std::cout << "\n";
        }
        std::cout << std::endl;
    }
};
