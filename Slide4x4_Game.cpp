#include "Slide4x4_Game.h"
#include <cstdlib>

SlideBoard::SlideBoard() : bgf::Board<char>(4, 4, BLANK) {
    // start positions
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool SlideBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int tx = move.get_x();
    int ty = move.get_y();
    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();
    char s = move.get_symbol();

    if (!in_bounds(tx, ty) || !in_bounds(fx, fy)) return false;
    if (board[fx][fy] != s) return false;        // your token must be at the start cell
    if (board[tx][ty] != BLANK) return false;    // the target must be empty

    // only one step (up, down, left or right)
    int distance = abs(tx - fx) + abs(ty - fy);
    if (distance != 1) return false;

    board[fx][fy] = BLANK;
    board[tx][ty] = s;
    n_moves++;
    return true;
}

bool SlideBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int tx = move.get_x();
    int ty = move.get_y();
    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();

    board[tx][ty] = BLANK;
    board[fx][fy] = move.get_symbol();
    n_moves--;
    return true;
}

bool SlideBoard::has_three(char symbol) const {
    // directions: right, down, down-right, down-left
    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            for (int d = 0; d < 4; d++) {
                bool all_same = true;
                for (int k = 0; k < 3; k++) {
                    int r = i + dx[d] * k;
                    int c = j + dy[d] * k;
                    if (!in_bounds(r, c) || board[r][c] != symbol) {
                        all_same = false;
                        break;
                    }
                }
                if (all_same) return true;
            }
        }
    }
    return false;
}

bool SlideBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool SlideBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= MAX_MOVES && !has_three(player.get_symbol());
}

std::unique_ptr<bgf::Board<char>> SlideBoard::clone() const {
    return std::make_unique<SlideBoard>(*this);
}

std::vector<bgf::Move<char>> SlideBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] != symbol) continue;
            for (int d = 0; d < 4; d++) {
                int r = i + dx[d];
                int c = j + dy[d];
                if (in_bounds(r, c) && board[r][c] == BLANK) {
                    moves.push_back(bgf::Move<char>(r, c, symbol, i, j));
                }
            }
        }
    }
    return moves;
}
