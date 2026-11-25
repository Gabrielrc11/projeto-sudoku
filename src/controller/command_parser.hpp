/**
 * @file command_parser.hpp
 * @brief Parser of the commands typed in the action screen.
 */

#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <cstdint>
#include <string>

/// Types of commands the player can type in the action screen.
enum class command_e : std::uint8_t {
  NONE,    //!< Invalid or unrecognized command.
  BACK,    //!< Empty input: go back to the main menu.
  PLACE,   //!< `p <row> <col> <digit>`: place a digit in a cell.
  REMOVE,  //!< `r <row> <col>`: remove a digit from a cell.
  CHECK,   //!< `c`: check the moves made so far.
  UNDO,    //!< `u`: undo the last move.
  SAVE,    //!< `s [filename]`: save the current match.
  FINISH,  //!< `f`: finish the match and see the result.
};

/// A command parsed from the player's input, with its arguments.
struct Command {
  command_e type = command_e::NONE;  //!< Type of command.
  int row = -1;                      //!< Row index in [0,8] (-1 if not used).
  int col = -1;                      //!< Column index in [0,8] (-1 if not used).
  int digit = 0;                     //!< Digit in [1,9] (0 if not used).
  std::string filename;              //!< Target file of the save command (may be empty).
};

/**
 * @brief Parses a line typed in the action screen into a Command.
 * @param input Line typed by the player.
 * @param error_msg Receives a description of the problem when the input is invalid.
 * @return The parsed command; its type is command_e::NONE when the input is invalid.
 */
Command parse_command(const std::string& input, std::string& error_msg);

#endif