/**
 * @file module_cli.hpp
 * @brief Command line options of the Sudoku game.
 */

#ifndef MODULE_CLI_HPP
#define MODULE_CLI_HPP

#include <string>

/// Options read from the command line.
struct RunningOptions {
    std::string match;       //!< Saved match file (.skm) to load, given with `-m`.
    std::string input_file;  //!< Puzzle file (.skp or .txt).
    short checks_left;       //!< Number of checks per match, given with `-c`.

    /// Creates the options with the default number of checks (3).
    RunningOptions() {
	    checks_left = 3;
    }
};

/**
 * @brief Reads the command line arguments.
 *
 * Prints the usage text and ends the program when `-h` is given
 * or when an argument is invalid.
 *
 * @param argc Number of arguments.
 * @param argv Argument list.
 * @return The options read.
 */
RunningOptions parse_cli_arguments(int argc, char** argv);

#endif