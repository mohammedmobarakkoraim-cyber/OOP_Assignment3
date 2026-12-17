#include "LookaheadAI.h"
#include <cstdlib>
#include <limits>
#include <memory>
#include <vector>

char LookaheadPlayer::opponent_symbol() const {
    if (symbol == 'X') return 'O';
    if (symbol == 'O') return 'X';
    if (symbol == 'S') return 'U';
    return 'S';
}

int LookaheadPlayer::evaluate(const bgf::Board<char>&) const {
    return 0;
}

int LookaheadPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> me(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // The game is finished (a faster win is better)
    if (sim_board.is_win(me)) return 1000 - depth;
    if (sim_board.is_win(opp)) return depth - 1000;
    if (sim_board.is_lose(me)) return depth - 1000;
    if (sim_board.is_lose(opp)) return 1000 - depth;
    if (sim_board.is_draw(me)) return 0;

    if (depth >= max_depth) return evaluate(sim_board);

    char who = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(who);
    if (moves.empty()) return 0;

    int best = is_maximizing ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        sim_board.update_board(move);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);

        if (is_maximizing && score > best) best = score;
        if (!is_maximizing && score < best) best = score;
    }
    return best;
}

std::optional<bgf::Move<char>> LookaheadPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    // Use a copy so the real game does not change
    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : moves) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }
    // If some moves are equally good, choose one randomly
    return best_moves[rand() % best_moves.size()];
}
