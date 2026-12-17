#include "Infinity_Game.h"

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, BLANK), winner(' ') {}

bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

    MoveRecord record;
    record.has_removed = false;
    record.old_winner = winner;

    // put the new mark
    board[x][y] = s;
    marks.push_back({ x, y, s });
    n_moves++;

    // check the win BEFORE removing the oldest mark (it may be in the line)
    if (has_line(s)) winner = s;

    // from the 7th move, remove the oldest mark
    // (but not if the player just won, so the line stays on the board)
    if (marks.size() > 6 && winner == ' ') {
        record.removed = marks.front();
        record.has_removed = true;
        board[record.removed.x][record.removed.y] = BLANK;
        marks.pop_front();
    }
    history.push_back(record);
    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    if (history.empty() || marks.empty()) return false;

    MoveRecord record = history.back();
    history.pop_back();

    // remove the mark that was placed (the newest one)
    Mark placed = marks.back();
    marks.pop_back();
    board[placed.x][placed.y] = BLANK;

    // put back the mark that was removed
    if (record.has_removed) {
        marks.push_front(record.removed);
        board[record.removed.x][record.removed.y] = record.removed.symbol;
    }
    winner = record.old_winner;
    n_moves--;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return winner == player.get_symbol();
}

// no draw in this game
bool InfinityBoard::is_draw(const bgf::Player<char>&) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) moves.push_back(bgf::Move<char>(i, j, symbol));
        }
    }
    return moves;
}
