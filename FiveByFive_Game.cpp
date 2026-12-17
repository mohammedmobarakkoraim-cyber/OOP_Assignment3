#include "FiveByFive_Game.h"

FiveBoard::FiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

bool FiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (n_moves >= LAST_MOVE) return false;

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool FiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

int FiveBoard::count_threes(char symbol) const {
    // directions: right, down, down-right, down-left
    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };
    int count = 0;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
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
                if (all_same) count++;
            }
        }
    }
    return count;
}

// After 24 moves we compare the number of three-in-a-rows
bool FiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < LAST_MOVE) return false;
    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    return count_threes(player.get_symbol()) > count_threes(other);
}

bool FiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < LAST_MOVE) return false;
    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    return count_threes(player.get_symbol()) < count_threes(other);
}

bool FiveBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == LAST_MOVE && count_threes('X') == count_threes('O');
}

std::unique_ptr<bgf::Board<char>> FiveBoard::clone() const {
    return std::make_unique<FiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= LAST_MOVE) return moves;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == BLANK) moves.push_back(bgf::Move<char>(i, j, symbol));
        }
    }
    return moves;
}

// ==================== FiveAI ====================

int FiveAI::evaluate(const bgf::Board<char>& board) const {
    const FiveBoard* five = dynamic_cast<const FiveBoard*>(&board);
    if (!five) return 0;
    return five->count_threes(symbol) - five->count_threes(opponent_symbol());
}
