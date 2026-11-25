/**
 * @file sudoku_view.hpp
 * @brief Functions that draw the game screens in the terminal (View).
 */

#ifndef SUDOKU_VIEW_HPP
#define SUDOKU_VIEW_HPP

#include <string>
#include <iostream>
#include <sstream>

#include "../lib/tcolor.hpp"
#include "../model/sudoku_board.hpp"

/// Functions that print the game screens (View of the MVC architecture).
namespace sudoku_view {

    /// Clear the terminal.
    void screen_flush();

    /// Prints the welcome banner for a new game.
    void print_welcome();

    /**
     * @brief Prints the welcome banner when a saved match was loaded.
     * @param match_name Name of the saved match file.
     */
    void print_resume_welcome(const std::string& match_name);

    /**
     * @brief Prints the main menu screen.
     * @param board Puzzle currently selected.
     * @param msg Text shown in the MSG field.
     */
    void print_menu(const SudokuBoard& board, const std::string &msg);

    /**
     * @brief Prints the board with a yes/no question.
     * @param board Puzzle currently selected.
     * @param question Question shown to the player.
     */
    void print_confirmation(const SudokuBoard& board, const std::string& question);

	/**
	 * @brief Prints the board grid.
	 * @param board Board to print.
	 * @param original Original puzzle values; negative values mark cells filled by the player.
	 * @param row Row of the last move, marked with '>' (-1 for none).
	 * @param col Column of the last move, marked with 'V' (-1 for none).
	 * @param show_check If true, player digits are shown green (correct) or red (wrong).
	 * @param show_invalid If true, the digit at (row, col) is shown in red.
	 */
	void print_board(const SudokuBoard& board, const std::array<SudokuBoard::value_type, 9*9> &original, int row = -1, int col = -1, bool show_check = false, bool show_invalid = false);

    /**
     * @brief Prints the command line usage text.
     * @param error_msg Error printed before the usage text (empty for none).
     */
    void print_usage(const std::string& error_msg = "");

    /**
     * @brief Prints an error message to the standard error.
     * @param error_msg Message to print.
     */
    void print_error(const std::string& error_msg);

    /// Prints the help screen with the Sudoku rules.
    void help_mode();

    /**
     * @brief Prints the action screen, where the match is played.
     * @param board Board of the current match.
     * @param original Original puzzle values.
     * @param checks_left Number of checks the player still has.
     * @param match_file Name of the file where the match is saved.
     * @param msg Text shown in the MSG field.
     * @param show_check Shows whether the player digits are correct.
     * @param row Row of the last move (-1 for none).
     * @param col Column of the last move (-1 for none).
     * @param show_invalid Highlights the last digit as a rule break.
     */
    void print_action(const SudokuBoard& board, const std::array<SudokuBoard::value_type, 9*9>& original , short checks_left, const std::string& match_file, const std::string& msg, bool show_check = false, int row = -1, int col = -1, bool show_invalid = false);

}

#endif
