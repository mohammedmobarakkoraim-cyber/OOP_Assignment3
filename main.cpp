#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include "Infinity_Game.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "Slide4x4_Game.h"
#include "Pyramid_Game.h"
#include <ctime>
#include <iostream>
#include <limits>

// Runs any game with char cells. It creates the board and the UI,
// gets the players from the UI and gives them to the GameEngine (the same for all games).
template <typename BoardType, typename UIType>
void play_char_game() {
    auto ui = std::make_shared<UIType>();
    auto board = std::make_shared<BoardType>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Numerical Tic-Tac-Toe uses int cells, so it needs GameEngine<int>
void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void show_menu() {
    std::cout << "\n==============================\n"
              << "   FCAI Board Games Menu\n"
              << "==============================\n"
              << " 1. Classic X-O (3x3)\n"
              << " 2. SUS\n"
              << " 3. Four-in-a-row\n"
              << " 4. 5 x 5 Tic-Tac-Toe\n"
              << " 5. Word Tic-Tac-Toe\n"
              << " 6. Misere Tic-Tac-Toe\n"
              << " 7. Diamond Tic-Tac-Toe\n"
              << " 8. 4 x 4 Tic-Tac-Toe\n"
              << " 9. Pyramid Tic-Tac-Toe\n"
              << "10. Numerical Tic-Tac-Toe\n"
              << "11. Infinity Tic-Tac-Toe\n"
              << "12. Memory Tic-Tac-Toe\n"
              << " 0. Exit\n"
              << "Choose a game: ";
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    while (true) {
        show_menu();

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (choice == 0) break;

        switch (choice) {
        case 1:  play_char_game<XOBoard, XOConsoleUI>(); break;
        case 2:  play_char_game<SusBoard, SusUI>(); break;
        case 3:  play_char_game<FourBoard, FourUI>(); break;
        case 4:  play_char_game<FiveBoard, FiveUI>(); break;
        case 5:  play_char_game<WordBoard, WordUI>(); break;
        case 6:  play_char_game<MisereBoard, MisereConsoleUI>(); break;
        case 7:  play_char_game<DiamondBoard, DiamondConsoleUI>(); break;
        case 8:  play_char_game<SlideBoard, SlideUI>(); break;
        case 9:  play_char_game<PyramidBoard, PyramidUI>(); break;
        case 10: play_numerical(); break;
        case 11: play_char_game<InfinityBoard, InfinityUI>(); break;
        case 12: play_char_game<MemoryBoard, MemoryConsoleUI>(); break;
        default: std::cout << "Invalid choice. Try again.\n"; break;
        }
    }
    return 0;
}
