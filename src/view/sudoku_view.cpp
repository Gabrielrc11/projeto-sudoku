/**
 * @file sudoku_view.cpp
 * @brief Implementation of the game screens.
 */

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
    
    void print_resume_welcome(const std::string& match_name) {
      std::ostringstream oss;

      oss <<  "==================================================\n"
		<< "  Welcome to a terminal version of Sudoku, v1.0\n"
		<< "  Copyright (C) 2020-2026, Selan\n"
		<< "==================================================\n\n";
      std::cout << TColor::colorize(oss.str(), TColor::RED);
      std::cout << TColor::colorize("Press enter to resume match saved in \"" + match_name + "\n", TColor::BRIGHT_GREEN);
    }

    void print_board(const SudokuBoard& board, const std::array<SudokuBoard::value_type, 9*9>& original, int row, int col, bool show_check, bool show_invalid) {
      std::cout << "     ";
      if (col != -1) {			// Search place for placing V
	  for (int i = 1; i < 10; ++i) {
	     if (i == col+1) {
		 std::cout << TColor::colorize("V", TColor::RED);
		 break;
	     }
	     std::cout << "  ";
	     if (i % 3 == 0) {
		 std::cout << "  ";
	     }
	  }
      }
      std::cout << "\n";
      std::cout << TColor::colorize("     1 2 3   4 5 6   7 8 9\n", TColor::BRIGHT_MAGENTA)
		<<                  "   +-------+-------+-------+\n";

      for (int i = 0; i < SudokuBoard::max_dim; i++) {
	if (i > 0 && i % 3 == 0) {
	  std::cout <<              "   |-------+-------+-------|\n";
	}

	std::cout << (row == i ? TColor::colorize(">", TColor::RED) : " ") << TColor::colorize(std::string(1, static_cast<char>('A' + i)), TColor::BRIGHT_MAGENTA) << " ";  // Sum ASCII value of 'A' to the row index to get the next letter.

	for (int j = 0; j < SudokuBoard::max_dim; j++) {
	  if (j % 3 == 0) {
	    std::cout << "| ";
	  }

	  SudokuBoard::value_type value{ board.get(i, j) };

	  if (value > 0) {
	    std::string digit = std::to_string(value);
	   
	    if (show_invalid && i == row && j == col) {
	      std::cout << TColor::colorize(digit, TColor::BRIGHT_RED) << " ";
	    } else if (show_check && !board.is_const(i, j)) {
	      short color = board.is_correct(i, j) ? TColor::BRIGHT_GREEN : TColor::BRIGHT_RED;
	      std::cout << TColor::colorize(digit, color) << " ";
	    } else if (original[i*(SudokuBoard::max_dim) + j] < 0) {
	      std::cout << TColor::colorize(digit, TColor::BRIGHT_CYAN) << " ";
	    } else {
	      std::cout << digit << " ";
	    }
	  } else {
	    std::cout << "  ";
	  }
	}
	std::cout << "|\n";
      }
      std::cout << "   +-------+-------+-------+\n";
    }

    void print_error(const std::string& error_msg) { std::cerr << error_msg << "\n"; }

    void print_usage(const std::string& error_msg) {
      if (!error_msg.empty()) {
	print_error(error_msg);
      }

      std::cout << "Usage: sudoku [-c <num>] [-m <match_file.skm>] [-h] <input_puzzle_file.skp>\n"
		<< "\tGame option:\n"
		<< "\t\t-h <num>\tPrint this help text.\n"
		<< "\t\t-c <num>\tNumber of checks per game. Default = 3.\n"
		<< "\t\t-m <match.skm>\tLoads a sudoku match previously saves.\n"
		<< "\t\t<input_puzzle_file.txt>\tFile that contains one or more puzzles.\n";
    }

    void print_menu(const SudokuBoard& board, const std::string& msg) {
	std::cout << TColor::colorize("|--------[ MAIN SCREEN ]--------|\n", TColor::BRIGHT_BLUE);

	print_board(board, board.getOriginal());
	std::cout << TColor::colorize("MSG: [ ", TColor::BRIGHT_MAGENTA) << TColor::colorize((msg.empty() ? " " : msg), TColor::YELLOW) << TColor::colorize(" ]\n\n", TColor::BRIGHT_MAGENTA);

	// Need to add 6-Save Game option if actual game not saved
	std::cout << TColor::colorize("1-Play ", TColor::GREEN) << 
	    TColor::colorize("|", TColor::BRIGHT_MAGENTA) << 
	    TColor::colorize(" 2-New Game ", TColor::GREEN) <<
	    TColor::colorize("|", TColor::BRIGHT_MAGENTA) << 
	    TColor::colorize(" 3-Load Saved Game ", TColor::GREEN) << 
	    TColor::colorize("|", TColor::BRIGHT_MAGENTA) << 
	    TColor::colorize(" 4-Quit ", TColor::GREEN) <<
	    TColor::colorize("|", TColor::BRIGHT_MAGENTA) << 
	    TColor::colorize(" 5-Help ", TColor::GREEN);
    
	std::cout << "\nSelect option [1,5] > ";

    }

    void print_confirmation(const SudokuBoard& board, const std::string& question) {
	    std::cout << TColor::colorize("|--------[ MAIN SCREEN ]--------|\n", TColor::BRIGHT_BLUE);

	    print_board(board, board.getOriginal());
	    std::cout << TColor::colorize("MSG: [ ", TColor::BRIGHT_MAGENTA) << TColor::colorize(question, TColor::BRIGHT_RED) << TColor::colorize(" ]\n\n", TColor::BRIGHT_MAGENTA);

	    std::cout << "Your choice [y/n] > ";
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

	/**
	 * @brief Prints a line in the form `label: [ value ]`.
	 * @param label Name of the field.
	 * @param value Value of the field (a blank is shown when empty).
	 */
	void print_info_line(const std::string& label, const std::string& value) {
		std::cout << TColor::colorize(label + ": [ ", TColor::BRIGHT_MAGENTA)
			  << TColor::colorize((value.empty() ? " " : value), TColor::BRIGHT_YELLOW)
			  << TColor::colorize(" ]\n", TColor::BRIGHT_MAGENTA);
	}

	/**
	 * @brief Joins a list of digits separated by spaces.
	 * @param digits Digits to join.
	 * @return The digits as text, e.g. "1 4 7".
	 */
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

	void print_action(const SudokuBoard& board, const std::array<SudokuBoard::value_type, 9*9>& original, short checks_left, const std::string& match_file, const std::string& msg, bool show_check, int row, int col, bool show_invalid) {
		std::cout << TColor::colorize("|--------[ ACTION MODE ]--------|\n", TColor::BRIGHT_BLUE);

		print_board(board, original, row, col, show_check, show_invalid);
		print_info_line("Checks left", std::to_string(checks_left));
		print_info_line("Digits left", format_digits(board.digits_left()));
		print_info_line("Match", match_file);
		print_info_line("MSG", msg);

		if (show_check || show_invalid) {
			std::cout << TColor::colorize("Press enter to continue.\n", TColor::BRIGHT_GREEN);
			return;
		}

		std::cout << TColor::colorize("\nCommands syntax:\n", TColor::CYAN)
			  << TColor::colorize("  'enter' (nothing typed)  -> back to main menu\n", TColor::CYAN)
			  << TColor::colorize("  p <row> <col> <digit>    -> place digit (row A-I, col 1-9, digit 1-9)\n", TColor::CYAN)
			  << TColor::colorize("  r <row> <col>            -> remove digit\n", TColor::CYAN)
			  << TColor::colorize("  c                        -> check moves\n", TColor::CYAN)
			  << TColor::colorize("  u                        -> undo last play\n", TColor::CYAN)
			  << TColor::colorize("  s [filename]             -> save game (default name if 'filename' is omitted)\n", TColor::CYAN);
		if (board.is_full()) {
			std::cout << TColor::colorize("  f                        -> finish game and see the result\n", TColor::BRIGHT_YELLOW);
		}
		std::cout << TColor::colorize("\nEnter command > ", TColor::BRIGHT_GREEN);
	}
}
