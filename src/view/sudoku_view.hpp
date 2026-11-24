#ifndef SUDOKU_VIEW_HPP
#define SUDOKU_VIEW_HPP

#include <string>
#include <iostream>
#include <sstream>

#include "../lib/tcolor.hpp"
#include "../model/sudoku_board.hpp"

namespace sudoku_view {

    void screen_flush();
    void print_welcome();
    void print_resume_welcome(const std::string& match_name);
    void print_menu(const SudokuBoard& board, const std::string &msg);
    void print_confirmation(const SudokuBoard& board, const std::string& question);
	void print_board(const SudokuBoard& board, const std::array<SudokuBoard::value_type, 9*9> &original, int row = -1, int col = -1, bool show_check = false, bool show_invalid = false);
    void print_usage(const std::string& error_msg = "");
    void print_error(const std::string& error_msg);
    void help_mode();
    void print_action(const SudokuBoard& board, const std::array<SudokuBoard::value_type, 9*9>& original , short checks_left, const std::string& match_file, const std::string& msg, bool show_check = false, int row = -1, int col = -1, bool show_invalid = false);

}

#endif
