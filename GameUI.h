#pragma once
// Base console UI for the games with two char symbols.
// Each game UI inherits from it and changes only what is different:
//   - make_ai()         : which Smart AI to create
//   - get_human_move()  : how the human types the move
#include "BoardGame_Framework.h"
#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>

class GameUI : public bgf::ConsoleUI<char> {
protected:
    char symbol1, symbol2;   // symbols of the two players

    // By default there is no Smart AI, so we use a random player
    virtual std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol) {
        std::cout << "Smart AI is not available for this game; using Random Computer.\n";
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }

    // Reads a number and asks again if the input is not a number
    int read_int(const std::string& message) {
        int value;
        std::cout << message;
        while (!(std::cin >> value)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. " << message;
        }
        return value;
    }

    std::shared_ptr<bgf::Player<char>> create_player(const std::string& label, char symbol) {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            return make_ai(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }

public:
    GameUI(char s1, char s2)
        : bgf::ConsoleUI<char>(3), symbol1(s1), symbol2(s2) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        auto p1 = create_player(std::string("Player 1 (") + symbol1 + ")", symbol1);
        auto p2 = create_player(std::string("Player 2 (") + symbol2 + ")", symbol2);
        return { p1, p2 };
    }

    // Default input: row then column
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")";
        int x = read_int(", enter row: ");
        int y = read_int("Enter column: ");
        return bgf::Move<char>(x, y, player.get_symbol());
    }
};
