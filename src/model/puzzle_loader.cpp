#include "puzzle_loader.hpp"

#include <cstdlib>
#include <fstream>
#include <stdexcept>

std::vector<SudokuBoard> read_puzzles(const std::string& file_path) {
  std::ifstream file(file_path);
  if (!file.is_open()) {
    throw std::runtime_error("Couldn't open " + file_path);
  }

  std::vector<SudokuBoard> puzzles;
  SudokuBoard::value_type value;

  while (file >> value) {
    SudokuBoard current_board;
    for (int i = 0; i < SudokuBoard::max_dim * SudokuBoard::max_dim; i++) {
      if (i > 0 && !(file >> value)) {
        throw std::runtime_error("Incomplete puzzle.");
      }
      if (std::abs(value) == 0 || std::abs(value) > 9) {
        throw std::runtime_error("Invalid value.");
      }
      current_board.set(i, value);
    }
    puzzles.push_back(current_board);
  }

  if (puzzles.empty()) {
    throw std::runtime_error("No puzzles found...");
  }
  return puzzles;
}
