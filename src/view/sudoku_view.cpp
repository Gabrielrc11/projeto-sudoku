#include "../model/sudoku_board.hpp"

#include <iostream>

namespace sudoku_view {

    void print_welcome() {
      std::cout << "==================================================\n"
		<< "  Welcome to a terminal version of Sudoku, v1.0\n"
		<< "  Copyright (C) 2020-2026, Selan\n"
		<< "==================================================\n\n"
		<< "Press enter to start.\n";
    }

    void print_board(const SudokuBoard& board) {
      std::cout << "    1 2 3   4 5 6   7 8 9\n"
		<< "  +-------+-------+-------+\n";

      for (int i = 0; i < SudokuBoard::max_dim; i++) {
	if (i > 0 && i % 3 == 0) {
	  std::cout << "  |-------+-------+-------|\n";
	}

	std::cout << static_cast<char>('A' + i) << " ";  // Sum ASCII value of 'A' to the row index to get the next letter.

	for (int j = 0; j < SudokuBoard::max_dim; j++) {
	  if (j % 3 == 0) {
	    std::cout << "| ";
	  }

	  SudokuBoard::value_type value{ board.get(i, j) };

	  if (value > 0) {
	    std::cout << value << " ";
	  } else {
	    std::cout << "  ";
	  }
	}
	std::cout << "|\n";
      }
      std::cout << "  +-------+-------+-------+\n";
    }

    void print_error(const std::string& error_msg) { std::cerr << error_msg << "\n"; }

    void print_usage(const std::string& error_msg) {
      if (!error_msg.empty()) {
	print_error(error_msg);
      }

      std::cout << "Usage: sudoku [-c <num>] [-m <match_file.skm>] [-h] <input_puzzle_file.skp>\n"
		<< "\tGame option:\n"
		<< "\t\t-c <num>\tNumber of checks per game. Default = 3.\n"
		<< "\t\t-m <match.skm>\tLoads a sudoku match previously saves.\n"
		<< "\t\t-h\tPrint this help text.\n";
    }

    void print_menu(const SudokuBoard& board, const std::string& msg) {
	std::cout << "|--------[ MAIN SCREEN ]--------|\n\n";

	print_board(board);
	std::cout << "MSG: [ " << (msg.empty() ? " " : msg) << " ]\n\n";

	std::cout << "1-Play | 2-New Game | 3-Load Saved Game | 4-Quit | 5-Help"; // Need to add 6-Save Game option if actual game not saved
    
	std::cout << "\nSelect option [1,5] > ";

    }

}
