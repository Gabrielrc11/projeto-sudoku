#ifndef SUDOKU_VIEW_HPP
#define SUDOKU_VIEW_HPP

#include <string>
#include <iostream>

#include "../model/sudoku_board.hpp"

namespace sudoku_view {

void print_welcome();
void print_menu(const SudokuBoard& board, const std::string &msg);
void print_board(const SudokuBoard& board);
void print_usage(const std::string& error_msg = "");
void print_error(const std::string& error_msg);
void help_mode() {
    std::cout << "|--------[ HELP MODE ]--------|\n\n" <<
		 "The goal of Sudoku is to fill a 9x9 grid so that each row, column\n" <<
		 "and 3x3 region contain all of the difits between 1 and 9.\n\n" <<

		 "\tThe Sudoku rules are:\n" <<
		 "\t1. Each row, column, and nonet can contain each number\n" <<
		 "\t   (typically 1 to 9) exactly once.\n" <<
		 "\t2. The sum of all numbers in any nonet, row, or column\n" <<
		 "\t   must be equal to 45.\n\n" <<

		 "Press enter to go back.\n";
}

}

#endif
