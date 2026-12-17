#include "SUS_Game.h"

SusBoard::SusBoard() : bgf::Board<char>(3, 3, BLANK), score_s(0), score_u(0) {}

// Counts the S-U-S lines that pass through the cell (x, y)
int SusBoard::count_new_sus(int x, int y) const {
    // the 8 lines of the board, each line has 3 cells
    int lines[8][3][2] = {
        { {0,0}, {0,1}, {0,2} }, { {1,0}, {1,1}, {1,2} }, { {2,0}, {2,1}, {2,2} },   // rows
        { {0,0}, {1,0}, {2,0} }, { {0,1}, {1,1}, {2,1} }, { {0,2}, {1,2}, {2,2} },   // columns
        { {0,0}, {1,1}, {2,2} }, { {0,2}, {1,1}, {2,0} }                              // diagonals
    };
    int count = 0;
    for (int k = 0; k < 8; k++) {
        bool passes_through = false;
        for (int c = 0; c < 3; c++) {
            if (lines[k][c][0] == x && lines[k][c][1] == y) passes_through = true;
        }
        if (!passes_through) continue;

        char a = board[lines[k][0][0]][lines[k][0][1]];
        char b = board[lines[k][1][0]][lines[k][1][1]];
        char c = board[lines[k][2][0]][lines[k][2][1]];
        if (a == 'S' && b == 'U' && c == 'S') count++;
    }
    return count;
}

bool SusBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (s != 'S' && s != 'U') return false;

    board[x][y] = s;
    n_moves++;

    int points = count_new_sus(x, y);
    if (s == 'S') score_s += points;
    else score_u += points;
    points_history.push_back(points);
    return true;
}

bool SusBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || points_history.empty()) return false;

    int points = points_history.back();
    points_history.pop_back();
    if (board[x][y] == 'S') score_s -= points;
    else score_u -= points;

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

int SusBoard::get_score(char symbol) const {
    return (symbol == 'S') ? score_s : score_u;
}

// The game ends when the board is full. The higher score wins.
bool SusBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char other = (player.get_symbol() == 'S') ? 'U' : 'S';
    return get_score(player.get_symbol()) > get_score(other);
}

bool SusBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char other = (player.get_symbol() == 'S') ? 'U' : 'S';
    return get_score(player.get_symbol()) < get_score(other);
}

bool SusBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && score_s == score_u;
}

std::unique_ptr<bgf::Board<char>> SusBoard::clone() const {
    return std::make_unique<SusBoard>(*this);
}

std::vector<bgf::Move<char>> SusBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) moves.push_back(bgf::Move<char>(i, j, symbol));
        }
    }
    return moves;
}

// ==================== SusAI ====================

// More points than the opponent is better
int SusAI::evaluate(const bgf::Board<char>& board) const {
    const SusBoard* sus = dynamic_cast<const SusBoard*>(&board);
    if (!sus) return 0;
    return sus->get_score(symbol) - sus->get_score(opponent_symbol());
}
