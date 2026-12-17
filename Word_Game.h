#pragma once
// Word Tic-Tac-Toe (Individual game #4)
// 3x3 board. Players place any letter. The first player who makes a valid 3-letter word
// in a line wins (the word can be read in both directions).
// The valid words are in the file dic.txt.
#include "BoardGame_Framework.h"
#include "GameUI.h"
#include "LookaheadAI.h"
#include <cctype>
#include <memory>
#include <set>
#include <string>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    // all copies of the board share the same dictionary
    std::shared_ptr<std::set<std::string>> words;

    bool is_word(const std::string& s) const;
    bool word_on_board() const;
    char last_mover() const; // X plays moves 1,3,5... and O plays moves 2,4,6...

public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordAI : public LookaheadPlayer {
public:
    // there are many moves (26 letters), so it looks only 2 moves ahead
    WordAI(std::string name, char symbol) : LookaheadPlayer(name, symbol, 2) {}
};

class WordUI : public GameUI {
protected:
    std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol) override {
        return std::make_shared<WordAI>(name, symbol);
    }
public:
    WordUI() : GameUI('X', 'O') {}

    // The human types row, column and a letter
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        std::cout << "\n" << player.get_name();
        int x = read_int(", enter row: ");
        int y = read_int("Enter column: ");
        char letter;
        std::cout << "Enter a letter: ";
        std::cin >> letter;
        return bgf::Move<char>(x, y, static_cast<char>(toupper(letter)));
    }
};
