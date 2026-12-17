#pragma once
// Smart AI used by the individual games.
// It uses minimax: it tries every move on a COPY of the board,
// then the opponent's replies, up to max_depth moves, and picks the best move.
// A game can override evaluate() to give a score when the game is not finished.
#include "BoardGame_Framework.h"
#include <optional>
#include <string>

class LookaheadPlayer : public bgf::Player<char> {
protected:
    int max_depth;

    char opponent_symbol() const;
    // Score of a game that is not finished. Default is 0.
    virtual int evaluate(const bgf::Board<char>& board) const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    LookaheadPlayer(std::string name, char symbol, int depth)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {}

    std::optional<bgf::Move<char>> choose_move() override;
};
