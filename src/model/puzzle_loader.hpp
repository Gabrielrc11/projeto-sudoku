#ifndef PUZZLE_LOADER_HPP
#define PUZZLE_LOADER_HPP

#include "sudoku_board.hpp"

std::vector<SudokuBoard> read_puzzles(const std::string& file_path);

#endif