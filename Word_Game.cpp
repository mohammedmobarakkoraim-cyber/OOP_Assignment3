#include "Word_Game.h"
#include <cctype>
#include <fstream>
#include <iostream>

WordBoard::WordBoard() : bgf::Board<char>(3, 3, BLANK) {
    // read dic.txt only once
    static std::shared_ptr<std::set<std::string>> loaded = nullptr;
    if (!loaded) {
        loaded = std::make_shared<std::set<std::string>>();
        std::ifstream file("dic.txt");
        if (!file) {
            std::cout << "Warning: dic.txt was not found. Put it next to the program.\n";
        }
        std::string line;
        while (file >> line) {
            // make the word upper case
            for (char& c : line) c = toupper(c);
            loaded->insert(line);
        }
    }
    words = loaded;
}

bool WordBoard::is_word(const std::string& s) const {
    return words->count(s) > 0;
}

// Checks the 8 lines. A line is good if the word (or its reverse) is in the dictionary
bool WordBoard::word_on_board() const {
    int lines[8][3][2] = {
        { {0,0}, {0,1}, {0,2} }, { {1,0}, {1,1}, {1,2} }, { {2,0}, {2,1}, {2,2} },
        { {0,0}, {1,0}, {2,0} }, { {0,1}, {1,1}, {2,1} }, { {0,2}, {1,2}, {2,2} },
        { {0,0}, {1,1}, {2,2} }, { {0,2}, {1,1}, {2,0} }
    };
    for (int k = 0; k < 8; k++) {
        std::string word = "";
        bool full = true;
        for (int c = 0; c < 3; c++) {
            char ch = board[lines[k][c][0]][lines[k][c][1]];
            if (ch == BLANK) full = false;
            word += ch;
        }
        if (!full) continue;

        std::string reversed(word.rbegin(), word.rend());
        if (is_word(word) || is_word(reversed)) return true;
    }
    return false;
}

char WordBoard::last_mover() const {
    return (n_moves % 2 == 1) ? 'X' : 'O';
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (!isalpha(static_cast<unsigned char>(letter))) return false;

    board[x][y] = static_cast<char>(toupper(letter));
    n_moves++;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

// The player who played last made the word
bool WordBoard::is_win(const bgf::Player<char>& player) const {
    return word_on_board() && last_mover() == player.get_symbol();
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !word_on_board();
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

// every empty cell with every letter
std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != BLANK) continue;
            for (char letter = 'A'; letter <= 'Z'; letter++) {
                moves.push_back(bgf::Move<char>(i, j, letter));
            }
        }
    }
    return moves;
}
