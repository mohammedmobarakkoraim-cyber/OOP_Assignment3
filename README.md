# CS213 - Assignment 3: Board Games Framework (C++)

Faculty of Computing and Artificial Intelligence, Cairo University
CS213: Object Oriented Programming - First Semester 2026-2027
Instructor: Dr. Mohammad El-Ramly | TA: Dalia | Sections: S41 / S42 (Lab 8)

A console game suite with 12 board games, built on top of the given board game framework
(`BoardGame_Framework.h`). The framework file was **not modified**. Every game is added by
inheriting from the framework classes (`Board<T>`, `Player<T>`, `ConsoleUI<T>`), and all games run
with the same `GameEngine<T>`.

## Team

| ID | Name | Individual games |
|---|---|---|
| 20230350 | محمد مبارك محمود كُريّم | #1 SUS, #2 Four-in-a-row |
| 20242309 | محمود حسين سيد | #3 5x5 Tic-Tac-Toe, #4 Word Tic-Tac-Toe |
| 20250799 | يوسف يحيى فتحى | #5 Misere Tic-Tac-Toe, #6 Diamond Tic-Tac-Toe |
| 20251367 | محمود خالد محمود صبري | #7 4x4 Tic-Tac-Toe, #8 Pyramid Tic-Tac-Toe |

Group games: #9 Numerical Tic-Tac-Toe, #11 Infinity Tic-Tac-Toe, #13 Memory Tic-Tac-Toe.

## Games

| No. | Game | Short rule | Input |
|---|---|---|---|
| 1 | Classic X-O | 3x3, three in a row | row, column |
| 2 | SUS | Player 1 plays S, player 2 plays U. Each S-U-S is a point. More points wins | row, column |
| 3 | Four-in-a-row | 6x7, marks fall to the lowest cell. Four in a line wins | column |
| 4 | 5 x 5 Tic-Tac-Toe | 24 moves. Each three-in-a-row is a point | row, column |
| 5 | Word Tic-Tac-Toe | Make a valid 3-letter word (from `dic.txt`) in a line | row, column, letter |
| 6 | Misere Tic-Tac-Toe | The player who makes three in a row **loses** | row, column |
| 7 | Diamond Tic-Tac-Toe | 13-cell diamond. A line of 3 and a line of 4 in different directions wins | row, column |
| 8 | 4 x 4 Tic-Tac-Toe | Slide tokens one step. Three in a line wins | from row, from column, to row, to column |
| 9 | Pyramid Tic-Tac-Toe | Pyramid of 1 + 3 + 5 cells. Three in a line wins | row, column |
| 10 | Numerical Tic-Tac-Toe | Odd numbers vs even numbers. A line that adds up to 15 wins | row, column, number |
| 11 | Infinity Tic-Tac-Toe | From the 7th move the oldest mark disappears. No draw | row, column |
| 12 | Memory Tic-Tac-Toe | Marks are hidden after they are placed | row, column |

For each game you can choose, for both players, **Human**, **Random Computer** or **Smart AI**.
Smart AI is available for games 2-9 (the individual games); the group games use the random player
when Smart AI is chosen.

## Build and run

You need a C++17 compiler.

**Command line (g++ / MinGW):**

```bash
g++ -std=c++17 *.cpp -o boardgames
./boardgames
```

**Visual Studio:** create a *Console App* project, add all the `.h` and `.cpp` files from this
folder, and build.

> `dic.txt` (the word list for Word Tic-Tac-Toe) must be in the folder where the program runs.
> In Visual Studio this is the project folder. If it is missing, the program prints a warning and
> the Word game cannot be won.

## Files

| File(s) | Content |
|---|---|
| `BoardGame_Framework.h` | The given framework (not changed) |
| `XO_Game.h/.cpp` | The given X-O example |
| `GameUI.h` | Base console UI used by most games |
| `LookaheadAI.h/.cpp` | Smart AI (minimax) used by the individual games |
| `SUS_Game.*`, `FourInRow_Game.*` | Games #1, #2 |
| `FiveByFive_Game.*`, `Word_Game.*` | Games #3, #4 |
| `Misere_Game.*`, `Diamond_Game.*` | Games #5, #6 (each has its own minimax AI) |
| `Slide4x4_Game.*`, `Pyramid_Game.*` | Games #7, #8 |
| `Numerical_Game.*`, `Infinity_Game.*`, `Memory_Game.*` | Group games #9, #11, #13 |
| `main.cpp` | The menu that connects all the games |
| `dic.txt` | Valid 3-letter words |

## Design in short

- **`Board<T>`** keeps the grid and the rules (`update_board`, `is_win`, `is_lose`, `is_draw`,
  and `undo_move`, `clone`, `get_valid_moves` for the AI and the random player).
- **`Player<T>`**: human, `RandomPlayer<T>`, or a Smart AI that overrides `choose_move()`.
- **`ConsoleUI<T>`** reads the moves and prints the board. Boards and AI classes have no `cin/cout`.
- **`GameEngine<T>`** controls the turns and the result. It is the same for every game.
- **`LookaheadPlayer`** is the shared AI. It tries the moves on a copy of the board (`clone()` and
  `undo_move()`) and looks a few moves ahead. Each game chooses the depth and, when needed, a score
  function (`evaluate()`).
- A game that needs a special move (for example 4x4 with its origin cell) uses the `Move<T>` class
  of the framework without changing it.

## Notes

- 4x4 Tic-Tac-Toe: the assignment has no draw rule, so a game is a draw after 60 moves.
- Word Tic-Tac-Toe: a word is valid if it is in `dic.txt` in either reading direction.
- The Windows GUI bonus is not included.
