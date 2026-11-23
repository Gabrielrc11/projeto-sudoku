#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <cstdint>
#include <string>

enum class command_e : std::uint8_t {
  NONE,
  BACK,
  PLACE,
  REMOVE,
  CHECK,
  UNDO,
  SAVE,
  FINISH,
};

struct Command {
  command_e type = command_e::NONE;
  int row = -1;
  int col = -1;
  int digit = 0;
  std::string filename;
};

Command parse_command(const std::string& input, std::string& error_msg);

#endif