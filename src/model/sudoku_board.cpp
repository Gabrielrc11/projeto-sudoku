#include "sudoku_board.hpp"

#include <algorithm>

SudokuBoard::SudokuBoard() {
  // Empty board.
  std::fill(m_board.begin(), m_board.end(), 0);
}

std::vector<SudokuBoard::value_type> SudokuBoard::digits_left() const {
  int digit_count[max_dim + 1] = {};
  for (auto value : m_board) {
    if (value > 0) {
      digit_count[value]++;
    }
  }

  std::vector<value_type> digits;
  for (value_type digit = 1; digit <= max_dim; digit++) {
    if (digit_count[digit] < max_dim) {
      digits.push_back(digit);
    }
  }
  return digits;
}
