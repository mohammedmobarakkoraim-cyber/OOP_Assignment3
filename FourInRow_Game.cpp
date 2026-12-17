#include "FourInRow_Game.h"

FourBoard::FourBoard() : bgf::Board<char>(6, 7, BLANK) {}

bool FourBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= 7) return false;

    // find the lowest empty cell in the column (start from the bottom)
    for (int i = 5; i >= 0; i--) {
        if (board[i][col] == BLANK) {
            board[i][col] = move.get_symbol();
            n_moves++;
            return true;
        }
    }
    return false; // the column is full
}

bool FourBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= 7) return false;

    // remove the top mark of the column
    for (int i = 0; i < 6; i++) {
        if (board[i][col] != BLANK) {
            board[i][col] = BLANK;
            n_moves--;
            return true;
        }
    }
    return false;
}

bool FourBoard::has_four(char symbol) const {
    // directions: right, down, down-right, down-left
    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            for (int d = 0; d < 4; d++) {
                int count = 0;
                int r = i;
                int c = j;
                while (count < 4 && in_bounds(r, c) && board[r][c] == symbol) {
                    count++;
                    r += dx[d];
                    c += dy[d];
                }
                if (count == 4) return true;
            }
        }
    }
    return false;
}

bool FourBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !has_four(player.get_symbol());
}

std::unique_ptr<bgf::Board<char>> FourBoard::clone() const {
    return std::make_unique<FourBoard>(*this);
}

std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int j = 0; j < 7; j++) {
        if (board[0][j] == BLANK) moves.push_back(bgf::Move<char>(0, j, symbol));
    }
    return moves;
}
