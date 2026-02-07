# Tic Tac Toe (Unbeatable AI) in C++

The main goal here was understanding Game Theory and the Minimax Algorithm.

## What is this?
Its a console-based Tic Tac Toe game where you can play against an AI.

* You can choose to go first (X) or second (O).
* The AI uses the Minimax Algorithm to calculate every possible future move.
* It is impossible to beat.The best you can get is a draw.

## How it Works
Unlike simple games that use random moves, this engine uses recursion to simulate the game tree.

* **Recursion:** The AI plays out the game to the very end in its "head" before making a move.
* **Scoring:** It assigns +10 for a win, -10 for a loss, and 0 for a draw.
* **Optimization:** I implemented a depth-based scoring system (`10 - depth`). This makes the AI "aggressive" as it prefers winning fewer moves even if both guarantee a win.

## Code Structure
* `TicTacToe` class handles all the game logic.
* `minimax()` is a private recursive function (the brain).
* `getBestMove()` acts as the driver that connects the game state to the algorithm.
* `main()` just handles the user input loop.

## How to Run
You just need a C++ compiler (like g++).
```bash
# Compile
g++ -o tictactoe main.cpp

# Run
./tictactoe

```

## What I Learned
* Why `std::vector` is better than raw arrays
* How Backtracking works (making a move, checking the result, and then *undoing* it to check the next one).
* Handling turn logic dynamically so the AI can play as either X or O.
