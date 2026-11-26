# Intro

This project implements a terminal version and a graphical version (GUI) of the Sudoku game.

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

# Building

Requirements: a C++17 compiler and CMake (version 3.40 or newer).

```
% cmake -S . -B build
% cmake --build build
```

This generates two executables inside `build/`:

- `sudoku`: the terminal version.
- `sudoku_gui`: the graphical version (see below).

The first build takes longer because CMake downloads and compiles [raylib](https://www.raylib.com/) 5.5 automatically (an internet connection is needed only that time).

On Linux, raylib needs the X11 and OpenGL development files. Most desktop distributions already have them; if the build complains about missing X11 headers, install them:

```
# Arch Linux
% sudo pacman -S libx11 libxrandr libxinerama libxcursor libxi mesa
# Ubuntu / Debian
% sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev
```

# Graphical interface (GUI)

Run it from the project root folder, so the default puzzle file is found:

```
% ./build/sudoku_gui
% ./build/sudoku_gui -h
Usage: sudoku_gui [-c <checks>] [-m <match.skm>] [puzzle_file]
  -c <checks>   checks available in each new match (default: 3)
  -m <match>    saved match (.skm) to open right away
  puzzle_file   .txt or .skp puzzle file (default: data/puzzles.txt)
```

Examples:

```
% ./build/sudoku_gui data/puzzles.skp      # use another puzzle file
% ./build/sudoku_gui -c 5                  # 5 checks per match
% ./build/sudoku_gui -m untitled_001.skm   # resume a saved match
```

# Features

The game offers:

- support to a colored output.
- the indication of _invalid_ plays, i.e. moves that breaks the Sudoku's basic rules.
- a simple interface.
- undoing actions.
- the possiblity of saving/resuming a match in progress.
- limited possibility of checking if a move is correct or not.
- a graphical interface (raylib), besides the terminal one.

# Author

UFRN/DIMAp, copyright 2020-2026.

Selan Santos
