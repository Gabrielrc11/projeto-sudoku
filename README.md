# Intro

This project implements a terminal version of the Sudoku game.

The **full description** of the project may be found [**here**](docs/sudoku_interativo.pdf).

# The game

According to the [wikipedia](https://en.wikipedia.org/wiki/Sudoku):

> Sudoku is a logic-based, combinatorial number-placement puzzle.
> The objective is to fill a 9×9 grid with digits so that each column, each row, and each of the nine 3×3 subgrids that compose the grid (also called "boxes", "blocks", or "regions") contain all of the digits from 1 to 9.
> The puzzle setter provides a partially completed grid, which for a well-posed puzzle has a single solution.

The Sudoku rules are:

1. Each row, column, and nonet can contain each number (typically 1 to 9) exactly once.
2. The sum of all numbers in any nonet, row, or column must be equal to 45.

# Input

A ascii file with puzzles, as the one available in [`data/puzzles.txt`](./data/puzzles.txt).

# Usage

```
% ./sudoku --help
Usage: sudoku [-c <num>] [-m <match_file.sdm>] [-h] <input_puzzle_file>
  Game options:
    -c  <num>       Number of checks per game. Default = 3.
    -m  <match.sdm> Loads a sudoku match previously saves.
    -h              Print this help text.
```

# Features

The game offers:

- support to a colored output.
- the indication of _invalid_ plays, i.e. moves that breaks the Sudoku's basic rules.
- a simple interface.
- undoing actions.
- the possiblity of saving/resuming a match in progress.
- limited possibility of checking if a move is correct or not.

# Author

UFRN/DIMAp, copyright 2020-2026.

Selan Santos
