/**
 * @file match_io.cpp
 * @brief Implementation of the reading and writing of saved matches (.skm files).
 */

#include "match_io.hpp"

#include <cstdint>
#include <filesystem>
#include <fstream>

namespace {

/// True if every cell of @p board holds a value that a real match could have.
bool is_consistent_board(const SudokuBoard& board) {
  for (int row = 0; row < SudokuBoard::max_dim; ++row) {
    for (int col = 0; col < SudokuBoard::max_dim; ++col) {
      auto solution = board.solution(row, col);
      auto value = board.get(row, col);

      if (solution < 1 || solution > 9 || value < -9 || value > 9 || value == 0) {
        return false;
      }
      if (value < 0 && -value != solution) {
        return false;
      }
      if (board.is_const(row, col) && value != solution) {
        return false;
      }
    }
  }
  return true;
}

}  // namespace

bool write_match_file(const std::string& path, const MatchData& match) {
  std::ofstream file(path, std::ios::binary);
  if (!file.is_open()) {
    return false;
  }

  match.board.write_binary(file);
  file.write(reinterpret_cast<const char*>(&match.max_checks), sizeof(match.max_checks));
  file.write(reinterpret_cast<const char*>(&match.checks_left), sizeof(match.checks_left));

  auto n_moves = static_cast<std::uint32_t>(match.history.size());
  file.write(reinterpret_cast<const char*>(&n_moves), sizeof(n_moves));
  for (const MatchMove& move : match.history) {
    auto type = static_cast<std::uint8_t>(move.type);
    auto row = static_cast<std::int8_t>(move.row);
    auto col = static_cast<std::int8_t>(move.col);
    file.write(reinterpret_cast<const char*>(&type), sizeof(type));
    file.write(reinterpret_cast<const char*>(&row), sizeof(row));
    file.write(reinterpret_cast<const char*>(&col), sizeof(col));
    file.write(reinterpret_cast<const char*>(&move.previous_value), sizeof(move.previous_value));
  }

  file.flush();
  return static_cast<bool>(file);
}

bool read_match_file(const std::string& path, MatchData& match) {
  std::error_code error;
  std::uintmax_t file_size = std::filesystem::file_size(path, error);

  if (error) {
    return false;
  }

  constexpr std::uintmax_t board_size =
      2ULL * SudokuBoard::max_dim * SudokuBoard::max_dim * sizeof(SudokuBoard::value_type);
  constexpr std::uintmax_t header_size = board_size + 2ULL * sizeof(short) + sizeof(std::uint32_t);
  constexpr std::uintmax_t move_size =
      sizeof(std::uint8_t) + 2 * sizeof(std::uint8_t) + sizeof(SudokuBoard::value_type);

  if (file_size < header_size || (file_size - header_size) % move_size != 0) {
    return false;
  }

  std::ifstream file(path, std::ios::binary);
  if (!file.is_open()) {
    return false;
  }

  SudokuBoard loaded_board;
  if (!loaded_board.read_binary(file)) {
    return false;
  }

  short loaded_max_checks;
  short loaded_checks_left;
  file.read(reinterpret_cast<char*>(&loaded_max_checks), sizeof(loaded_max_checks));
  file.read(reinterpret_cast<char*>(&loaded_checks_left), sizeof(loaded_checks_left));

  if (!file || loaded_max_checks < 0 || loaded_checks_left < 0 || loaded_checks_left > loaded_max_checks) {
    return false;
  }

  std::uint32_t n_moves;
  file.read(reinterpret_cast<char*>(&n_moves), sizeof(n_moves));

  if (!file || n_moves > 1000000 || n_moves != (file_size - header_size) / move_size) {
    return false;
  }

  std::vector<MatchMove> loaded_history;
  loaded_history.reserve(n_moves);

  for (std::uint32_t i = 0; i < n_moves; ++i) {
    std::uint8_t type;
    std::uint8_t row;
    std::uint8_t col;
    SudokuBoard::value_type previous_value;

    file.read(reinterpret_cast<char*>(&type), sizeof(type));
    file.read(reinterpret_cast<char*>(&row), sizeof(row));
    file.read(reinterpret_cast<char*>(&col), sizeof(col));
    file.read(reinterpret_cast<char*>(&previous_value), sizeof(previous_value));

    if (!file) {
      return false;
    }

    bool valid_type = type == static_cast<std::uint8_t>(command_e::PLACE) ||
                      type == static_cast<std::uint8_t>(command_e::REMOVE);
    bool valid_cell = row < SudokuBoard::max_dim && col < SudokuBoard::max_dim;
    bool valid_value = previous_value >= -9 && previous_value <= 9 && previous_value != 0;

    if (!valid_type || !valid_cell || !valid_value) {
      return false;
    }

    loaded_history.push_back({ static_cast<command_e>(type), row, col, previous_value });
  }

  if (!is_consistent_board(loaded_board)) {
    return false;
  }

  match.board = loaded_board;
  match.max_checks = loaded_max_checks;
  match.checks_left = loaded_checks_left;
  match.history = std::move(loaded_history);
  return true;
}

std::string next_untitled_match_name() {
  int counter = 1;
  while (true) {
    std::string number = std::to_string(counter);
    if (number.size() < 3) {
      number = std::string(3 - number.size(), '0') + number;
    }
    std::string name = "untitled_" + number + ".skm";
    if (!std::filesystem::exists(name)) {
      return name;
    }
    counter++;
  }
}
