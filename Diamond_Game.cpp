#include "Diamond_Game.h"
#include <cstdlib>
#include <iostream>
#include <limits>

// The 4 directions of a line: right, down, down-right, down-left
const int DX[4] = { 0, 1, 1, 1 };
const int DY[4] = { 1, 0, 1, -1 };

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, BLANK) {
    // Mark the cells that are outside the diamond
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (!is_inside(i, j)) {
                board[i][j] = OUTSIDE;
            }
        }
    }
}

bool DiamondBoard::is_inside(int r, int c) const {
    // distance from the center (2,2) must be at most 2
    return abs(r - 2) + abs(c - 2) <= 2;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // Cells outside the diamond are not BLANK, so they are rejected here too
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == OUTSIDE) {
        return false;
    }
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool DiamondBoard::has_win(char symbol) const {
    // longest[d] = the longest line of this symbol in direction d
    int longest[4] = { 0, 0, 0, 0 };

    for (int d = 0; d < 4; d++) {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                // count how many marks in a row start from (i, j) in direction d
                int count = 0;
                int r = i;
                int c = j;
                while (in_bounds(r, c) && board[r][c] == symbol) {
                    count++;
                    r += DX[d];
                    c += DY[d];
                }
                if (count > longest[d]) {
                    longest[d] = count;
                }
            }
        }
    }

    // Need a line of 3 in one direction and a line of 4 in a different direction
    for (int a = 0; a < 4; a++) {
        for (int b = 0; b < 4; b++) {
            if (a != b && longest[a] >= 3 && longest[b] >= 4) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_win(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == TOTAL_CELLS && !has_win(player.get_symbol());
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

// ==================== DiamondMinimaxPlayer ====================

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

// Returns a score for this AI: positive = good for the AI, negative = good for the opponent.
// The AI only looks MAX_DEPTH moves ahead because the full game tree is too big.
int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> me(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me)) return 10 - depth;      // faster win = better
    if (sim_board.is_win(opp)) return depth - 10;     // slower loss = better
    if (sim_board.is_draw(me)) return 0;
    if (depth >= MAX_DEPTH) return 0;                 // stop looking ahead

    int best;
    if (is_maximizing) {
        best = std::numeric_limits<int>::min();
        std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(this->symbol);
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(move);
            if (score > best) best = score;
        }
    }
    else {
        best = std::numeric_limits<int>::max();
        std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(opponent_symbol());
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, true);
            sim_board.undo_move(move);
            if (score < best) best = score;
        }
    }
    return best;
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    // Work on a copy so the real game is not changed
    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : moves) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n     ";
    for (int j = 0; j < 5; j++) {
        std::cout << " " << j << "  ";
    }
    std::cout << "\n";

    for (int i = 0; i < 5; i++) {
        std::cout << "  " << i << "  ";
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == DiamondBoard::OUTSIDE) {
                std::cout << "    ";               // not part of the diamond
            }
            else if (matrix[i][j] == DiamondBoard::BLANK) {
                std::cout << "[.] ";               // empty cell
            }
            else {
                std::cout << "[" << matrix[i][j] << "] ";
            }
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
