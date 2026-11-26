#ifndef MATCH_IO_HPP
#define MATCH_IO_HPP

/**
 * @file match_io.hpp
 * @brief Reading and writing of saved matches (.skm files).
 *
 * Shared by the terminal and the graphical versions, so a match saved in one
 * of them can be loaded in the other.
 *
 * File layout (binary):
 *   board (original + current values) | max_checks | checks_left |
 *   number of moves | moves [type, row, col, previous_value]
 */

#include <string>
#include <vector>

#include "controller/command_parser.hpp"  // where command_e is defined.
#include "sudoku_board.hpp"

/// A move stored in the match history (only PLACE and REMOVE are saved).
struct MatchMove {
  command_e type;
  int row;
  int col;
  SudokuBoard::value_type previous_value;

  bool operator==(const MatchMove& other) const {
    return type == other.type && row == other.row && col == other.col &&
           previous_value == other.previous_value;
  }
};

/// Everything stored in a .skm file.
struct MatchData {
  SudokuBoard board;
  short max_checks = 3;
  short checks_left = 3;
  std::vector<MatchMove> history;
};

/**
 * @brief Writes @p match to the file @p path.
 * @return true if the whole match was written.
 */
bool write_match_file(const std::string& path, const MatchData& match);

/**
 * @brief Reads and validates the match stored in @p path.
 * @param match Filled in only if the file is valid.
 * @return true if the file was read and its content is valid.
 */
bool read_match_file(const std::string& path, MatchData& match);

/// Returns the first name "untitled_NNN.skm" that doesn't exist in the current folder.
std::string next_untitled_match_name();

#endif
