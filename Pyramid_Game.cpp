#include "Pyramid_Game.h"

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
    // top row: only column 2 is used
    for (int j = 0; j < 5; j++) {
        if (j != 2) board[0][j] = OUTSIDE;
    }
    // middle row: columns 1, 2, 3 are used
    board[1][0] = OUTSIDE;
    board[1][4] = OUTSIDE;
    // bottom row: all columns are used
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    // cells outside the pyramid are not BLANK, so they are rejected
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == OUTSIDE) return false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool PyramidBoard::has_line(char s) const {
    // all the lines of 3 cells in the pyramid
    int lines[7][3][2] = {
        { {1,1}, {1,2}, {1,3} },   // middle row
        { {2,0}, {2,1}, {2,2} },   // bottom row (3 parts)
        { {2,1}, {2,2}, {2,3} },
        { {2,2}, {2,3}, {2,4} },
        { {0,2}, {1,2}, {2,2} },   // middle column
        { {0,2}, {1,1}, {2,0} },   // left diagonal
        { {0,2}, {1,3}, {2,4} }    // right diagonal
    };
    for (int k = 0; k < 7; k++) {
        if (board[lines[k][0][0]][lines[k][0][1]] == s &&
            board[lines[k][1][0]][lines[k][1][1]] == s &&
            board[lines[k][2][0]][lines[k][2][1]] == s) {
            return true;
        }
    }
    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_line(player.get_symbol());
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == BLANK) moves.push_back(bgf::Move<char>(i, j, symbol));
        }
    }
    return moves;
}
