#include "sudoku_view.hpp"
#include "../model/sudoku_board.hpp"
#include "tcolor.hpp"

#include <iostream>

namespace sudoku_view {

    void screen_flush() {
	std::cout << "\033[2J\033[H";
    }

    void print_welcome() {
      std::ostringstream oss;

      oss <<  "==================================================\n"
		<< "  Welcome to a terminal version of Sudoku, v1.0\n"
		<< "  Copyright (C) 2020-2026, Selan\n"
		<< "==================================================\n\n";
      std::cout << TColor::colorize(oss.str(), TColor::RED);
      std::cout << TColor::colorize("Press enter to start.\n", TColor::BRIGHT_GREEN);

    }

    void print_board(const SudokuBoard& board, int row, int col, bool show_check, bool show_result) {
      std::cout << TColor::colorize("    1 2 3   4 5 6   7 8 9\n", TColor::MAGENTA)
		<< "  +-------+-------+-------+\n";

      for (int i = 0; i < SudokuBoard::max_dim; i++) {
	if (i > 0 && i % 3 == 0) {
	  std::cout << "  |-------+-------+-------|\n";
	}

	std::cout << TColor::colorize(std::string(1, static_cast<char>('A' + i)), TColor::MAGENTA) << " ";  // Sum ASCII value of 'A' to the row index to get the next letter.

	for (int j = 0; j < SudokuBoard::max_dim; j++) {
	  if (j % 3 == 0) {
	    std::cout << "| ";
	  }

	  SudokuBoard::value_type value{ board.get(i, j) };

	  if (value > 0) {
	    std::string digit = std::to_string(value);
	    if (show_check && !board.is_const(i, j)) {
	      short color = board.is_correct(i, j) ? TColor::GREEN : TColor::RED;
	      std::cout << TColor::colorize(digit, color) << " ";
	    } else if (show_result && !board.is_const(i, j)) {
	      short color = board.is_correct(i, j) ? TColor::BLUE : TColor::RED;
	      std::cout << TColor::colorize(digit, color) << " ";
	    } else {
	      std::cout << digit << " ";
	    }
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
	std::cout << TColor::colorize("|--------[ MAIN SCREEN ]--------|\n\n", TColor::BRIGHT_BLUE);

	print_board(board);
	std::cout << TColor::colorize("MSG: [ ", TColor::MAGENTA) << TColor::colorize((msg.empty() ? " " : msg), TColor::YELLOW) << TColor::colorize(" ]\n\n", TColor::MAGENTA);

	// Need to add 6-Save Game option if actual game not saved
	std::cout << TColor::colorize("1-Play ", TColor::GREEN) << 
	    TColor::colorize("|", TColor::MAGENTA) << 
	    TColor::colorize(" 2-New Game ", TColor::GREEN) <<
	    TColor::colorize("|", TColor::MAGENTA) << 
	    TColor::colorize(" 3-Load Saved Game ", TColor::GREEN) << 
	    TColor::colorize("|", TColor::MAGENTA) << 
	    TColor::colorize(" 4-Quit ", TColor::GREEN) <<
	    TColor::colorize("|", TColor::MAGENTA) << 
	    TColor::colorize(" 5-Help ", TColor::GREEN);
    
	std::cout << "\nSelect option [1,5] > ";

    }

	void help_mode() {
		std::cout << TColor::colorize("|--------[ HELP MODE ]--------|\n\n", TColor::BRIGHT_BLUE); 
		std::ostringstream oss;
		oss <<   "The goal of Sudoku is to fill a 9x9 grid so that each row, column\n" <<
			 "and 3x3 region contain all of the difits between 1 and 9.\n\n" <<

			 "\tThe Sudoku rules are:\n" <<
			 "\t1. Each row, column, and nonet can contain each number\n" <<
			 "\t   (typically 1 to 9) exactly once.\n" <<
			 "\t2. The sum of all numbers in any nonet, row, or column\n" <<
			 "\t   must be equal to 45.\n\n" <<

			 "Press enter to go back.\n";
		std::cout << TColor::colorize(oss.str(), TColor::BRIGHT_GREEN);
	}

	void print_info_line(const std::string& label, const std::string& value) {
		std::cout << TColor::colorize(label + ": [ ", TColor::MAGENTA)
			  << TColor::colorize((value.empty() ? " " : value), TColor::YELLOW)
			  << TColor::colorize(" ]\n", TColor::MAGENTA);
	}

	std::string format_digits(const std::vector<SudokuBoard::value_type>& digits) {
		std::string text;
		for (auto digit : digits) {
			text += std::to_string(digit) + " ";
		}
		if (!text.empty()) {
			text.pop_back();
		}
		return text;
	}

	void print_action(const SudokuBoard& board, short checks_left, const std::string& match_file, const std::string& msg, bool show_check) {
		std::cout << TColor::colorize("|--------[ ACTION MODE ]--------|\n\n", TColor::BRIGHT_BLUE);

		print_board(board, -1, -1, show_check);
		print_info_line("Checks left", std::to_string(checks_left));
		print_info_line("Digits left", format_digits(board.digits_left()));
		print_info_line("Match", match_file);
		print_info_line("MSG", msg);

		if (show_check) {
			std::cout << TColor::colorize("Press enter to continue.\n", TColor::BRIGHT_GREEN);
			return;
		}

		std::cout << TColor::colorize("\nCommands syntax:\n", TColor::GREEN)
			  << TColor::colorize("  'enter' (nothing typed)  -> back to main menu\n", TColor::GREEN)
			  << TColor::colorize("  p <row> <col> <digit>    -> place digit (row A-I, col 1-9, digit 1-9)\n", TColor::GREEN)
			  << TColor::colorize("  r <row> <col>            -> remove digit\n", TColor::GREEN)
			  << TColor::colorize("  c                        -> check moves\n", TColor::GREEN)
			  << TColor::colorize("  u                        -> undo last play\n", TColor::GREEN)
			  << TColor::colorize("  s [filename]             -> save game (default name if 'filename' is omitted)\n", TColor::GREEN);
		if (board.is_full()) {
			std::cout << TColor::colorize("  f                        -> finish match\n", TColor::GREEN);
		}
		std::cout << TColor::colorize("\nEnter command > ", TColor::BRIGHT_GREEN);
	}

	void print_finish(const SudokuBoard& board, bool solved) {
		std::cout << TColor::colorize("|--------[ FINISHED MATCH ]--------|\n\n", TColor::BRIGHT_BLUE);

		print_board(board, -1, -1, false, true);

		if (solved) {
			std::cout << TColor::colorize("\nCongratulations, you solved the puzzle!\n", TColor::BRIGHT_GREEN);
		} else {
			std::cout << TColor::colorize("\nSorry, you lost. The digits in red are wrong.\n", TColor::BRIGHT_RED);
		}
		std::cout << TColor::colorize("Press enter to go back to the main menu.\n", TColor::BRIGHT_GREEN);
	}
}
