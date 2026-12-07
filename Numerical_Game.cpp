#include "Numerical_Game.h"
#include <iomanip>
#include <iostream>
#include <limits>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::number_used(int n) const {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == n) return true;
    return false;
}

bool NumericalBoard::line_sums_to_15() const {
    auto full15 = [&](int a, int b, int c) {
        return a != BLANK && b != BLANK && c != BLANK && a + b + c == 15;
    };
    for (int i = 0; i < 3; ++i) {
        if (full15(board[i][0], board[i][1], board[i][2])) return true; // row
        if (full15(board[0][i], board[1][i], board[2][i])) return true; // column
    }
    return full15(board[0][0], board[1][1], board[2][2]) ||
           full15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x(), y = move.get_y(), num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (num < 1 || num > 9 || number_used(num)) return false;

    // Moves 1,3,5,... (n_moves even before the move) belong to the odd player
    bool oddTurn = (n_moves % 2 == 0);
    if ((num % 2 != 0) != oddTurn) return false;

    board[x][y] = num;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    if (n_moves == 0 || !line_sums_to_15()) return false;
    // The player who made the last move is the one who completed the line
    bool lastMoverIsOdd = (n_moves % 2 == 1);
    bool playerIsOdd = (player.get_symbol() % 2 != 0);
    return lastMoverIsOdd == playerIsOdd;
}

bool NumericalBoard::is_draw(const bgf::Player<int>&) const {
    return n_moves == 9 && !line_sums_to_15();
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    bool odd = (symbol % 2 != 0);
    for (int num = odd ? 1 : 2; num <= 9; num += 2) {
        if (number_used(num)) continue;
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j)
                if (board[i][j] == BLANK) moves.emplace_back(i, j, num);
    }
    return moves;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    int n = static_cast<int>(matrix.size());
    std::cout << "\n    ";
    for (int j = 0; j < n; ++j) std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * n, '-') << "\n";
    for (int i = 0; i < n; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < n; ++j) {
            if (matrix[i][j] == 0) std::cout << std::setw(cell_width) << ' ' << " |";
            else std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        }
        std::cout << "\n   " << std::string((cell_width + 2) * n, '-') << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            std::cout << "Smart AI is not available for this game; using Random Computer.\n";
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    // symbol 1 = odd player, symbol 2 = even player (only the parity matters)
    return { create_player("Player 1 (odd numbers)", 1),
             create_player("Player 2 (even numbers)", 2) };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    bool odd = (player.get_symbol() % 2 != 0);
    int x, y, num;
    std::cout << "\n" << player.get_name() << ", enter x y and a number ("
              << (odd ? "1,3,5,7,9" : "2,4,6,8") << "): ";
    while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 || num < 1 || num > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x y (0-2) and a number (1-9): ";
    }
    return bgf::Move<int>(x, y, num);
}
