/**
 * @file sudoku_board.cpp
 * @brief Implementation of the Sudoku board.
 */

#include "sudoku_board.hpp"

#include <algorithm>
#include "tcolor.hpp"

SudokuBoard::SudokuBoard() {
  // Empty board.
  std::fill(m_original.begin(), m_original.end(), 0);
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

bool SudokuBoard::is_full() const {
  return std::all_of(m_board.begin(), m_board.end(), [](value_type value) { return value > 0; });
}

bool SudokuBoard::is_solved() const {
  for (std::size_t i = 0; i < m_board.size(); i++) {
    if (m_board[i] != std::abs(m_original[i])) {
      return false;
    }
  }
  return true;
}

bool SudokuBoard::place (int row, int col, int value) {
    if (row < 0 || row > 8 || col < 0 || col > 8 || is_const(row, col)) {
	return false;
    }
    m_board[row*max_dim + col] = value;
    return true;
}

bool SudokuBoard::is_valid_play(int row, int col, value_type digit) const {
    for (int i = 0; i < max_dim; ++i) {
        for (int j = 0; j < max_dim; ++j) {
            bool is_target_cell = (i == row && j == col);
            if (is_target_cell || get(i, j) != digit) {
                continue;
            }

            bool same_row = (i == row);
            bool same_col = (j == col);
            bool same_region = (i / 3 == row / 3) && (j / 3 == col / 3);

            if (same_row || same_col || same_region) {
                return false;
            }
        }
    }
    return true;
}

bool SudokuBoard::undo (int row, int col, int value_prev) {
    if (row < 0 || row > 8 || col < 0 || col > 8) {
	return false;
    }
    m_board[row*max_dim + col] = value_prev;
    return true;
}

bool SudokuBoard::remove (int row, int col) {
    if (row < 0 || row > 8 || col < 0 || col > 8 || is_const(row, col) || m_board[row*max_dim + col] <= 0) {
	return false;
    }
    m_board[row*max_dim + col] = m_original[row*max_dim + col];
    return true;
}

void SudokuBoard::write_binary(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(m_original.data()), sizeof(value_type) * m_original.size());
    out.write(reinterpret_cast<const char*>(m_board.data()), sizeof(value_type) * m_board.size());
}

bool SudokuBoard::read_binary(std::istream &in) {
    std::array<value_type, max_dim * max_dim> original;
    std::array<value_type, max_dim * max_dim> board;

    in.read(reinterpret_cast<char*>(original.data()), sizeof(value_type) * original.size());

    if (!in) {
	return false;
    }

    in.read(reinterpret_cast<char*>(board.data()), sizeof(value_type) * board.size()); 	
    if (!in) {
	return false;
    }

    m_original = original;
    m_board = board;

    return true;

}

std::array<short, 9*9> SudokuBoard::getOriginal() const {
    return m_original;
}
