/**
 * @file command_parser.cpp
 * @brief Implementation of the action screen command parser.
 */

#include "command_parser.hpp"

#include <cctype>
#include <sstream>
#include <vector>

namespace {

/**
 * @brief Converts a row letter to its index.
 * @param token Text to convert.
 * @param row Receives the row index in [0,8].
 * @return false if the token is not a valid row.
 */
bool parse_row(const std::string& token, int& row) {
  if (token.size() != 1) {
    return false;
  }
  char letter = std::toupper(token[0]);
  if (letter < 'A' || letter > 'I') {
    return false;
  }
  row = letter - 'A';
  return true;
}

/**
 * @brief Converts a digit token to its integer value.
 * @param token Text to convert.
 * @param number Receives the value in [1,9].
 * @return false if the token is not a digit from 1 to 9.
 */
bool parse_one_to_nine(const std::string& token, int& number) {
  if (token.size() != 1 || token[0] < '1' || token[0] > '9') {
    return false;
  }
  number = token[0] - '0';
  return true;
}

}  // namespace

Command parse_command(const std::string& input, std::string& error_msg) {
  Command command;

  if (input.empty()) {
    command.type = command_e::BACK;
    return command;
  }

  std::istringstream iss(input);
  std::vector<std::string> tokens;
  std::string token;
  while (iss >> token) {
    tokens.push_back(token);
  }

  if (tokens.empty()) {
    error_msg = "Empty command. Press enter with nothing typed to go back.";
    return command;
  }

  const std::string& name = tokens[0];
  std::size_t n_args = tokens.size() - 1;

  if (name == "p") {
    if (n_args != 3) {
      error_msg = "Usage: p <row> <col> <digit>.";
      return command;
    }
    int row, col, digit;
    if (!parse_row(tokens[1], row)) {
      error_msg = "Invalid row '" + tokens[1] + "'. Use A-I.";
      return command;
    }
    if (!parse_one_to_nine(tokens[2], col)) {
      error_msg = "Invalid column '" + tokens[2] + "'. Use 1-9.";
      return command;
    }
    if (!parse_one_to_nine(tokens[3], digit)) {
      error_msg = "Invalid digit '" + tokens[3] + "'. Use 1-9.";
      return command;
    }
    command.type = command_e::PLACE;
    command.row = row;
    command.col = col - 1;
    command.digit = digit;
  } else if (name == "r") {
    if (n_args != 2) {
      error_msg = "Usage: r <row> <col>.";
      return command;
    }
    int row, col;
    if (!parse_row(tokens[1], row)) {
      error_msg = "Invalid row '" + tokens[1] + "'. Use A-I.";
      return command;
    }
    if (!parse_one_to_nine(tokens[2], col)) {
      error_msg = "Invalid column '" + tokens[2] + "'. Use 1-9.";
      return command;
    }
    command.type = command_e::REMOVE;
    command.row = row;
    command.col = col - 1;
  } else if (name == "c" || name == "u" || name == "f") {
    if (n_args != 0) {
      error_msg = "Command '" + name + "' takes no arguments.";
      return command;
    }
    if (name == "c") {
      command.type = command_e::CHECK;
    } else if (name == "u") {
      command.type = command_e::UNDO;
    } else {
      command.type = command_e::FINISH;
    }
  } else if (name == "s") {
    if (n_args > 1) {
      error_msg = "Usage: s [filename].";
      return command;
    }
    command.type = command_e::SAVE;
    if (n_args == 1) {
      command.filename = tokens[1];
    }
  } else {
    error_msg = "Unknown command '" + name + "'.";
  }

  return command;
}
