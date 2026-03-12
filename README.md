# Trivia Tic-Tac-Toe (C Project)

## Overview

Trivia Tic-Tac-Toe is a console-based game written in C that combines a traditional Tic-Tac-Toe board with trivia questions. Players must correctly answer a trivia question before they are allowed to place their mark on the board.

The project demonstrates concepts such as file handling, structures, randomization, and modular programming in C.

## Features

* Two-player Tic-Tac-Toe game
* Trivia-based gameplay mechanic
* Questions loaded from an external file
* Random question selection
* Input validation for moves
* Automatic winner detection

## How the Game Works

1. The game loads trivia questions from a file named `trivia.txt`.
2. Two players take turns playing as **X** and **O**.
3. Before placing a mark, the player must answer a trivia question.
4. If the answer is correct, the player can place their mark on the board.
5. If the answer is incorrect, the player's turn is skipped.
6. The first player to get three marks in a row wins the game.

## Project Structure

```
Trivia-TicTacToe
│
├── code.c          # Main game source code
├── trivia.txt      # File containing trivia questions
└── README.md       # Project documentation
```

## Technologies Used

* C Programming Language
* Standard C Libraries

  * stdio.h
  * stdlib.h
  * string.h
  * time.h

## Compilation and Execution

### Compile the program

```
gcc code.c -o trivia_game
```

### Run the program

```
./trivia_game
```

## Example Gameplay

* Player X is asked a trivia question.
* If Player X answers correctly, they can choose a position on the Tic-Tac-Toe board.
* If the answer is wrong, their turn is skipped.
* The game continues until a player wins or the board is full.

## Learning Objectives

This project demonstrates:

* File handling in C
* Structures for storing complex data
* Random number generation
* Game logic implementation
* Modular programming with functions

## Future Improvements

* Add a larger question database
* Implement single-player mode against computer
* Add difficulty levels
* Improve user interface

## Author

Created as part of a C programming course project.
