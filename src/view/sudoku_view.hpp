#ifndef SUDOKU_VIEW_HPP
#define SUDOKU_VIEW_HPP

#include <string>

#include "model/sudoku_board.hpp"

namespace sudoku_view {

void print_welcome();
void print_board(const SudokuBoard& board);
void print_usage(const std::string& error_msg = "");
void print_error(const std::string& error_msg);

}

#endif