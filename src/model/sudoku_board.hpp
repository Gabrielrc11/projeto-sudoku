#ifndef SUDOKU_BOARD_H
#define SUDOKU_BOARD_H

/*!
 * Sudoku board.
 */

/// This class stores values for a 9x9 Sudoku board.
#include <vector>
#include <fstream>
#include <array>
class SudokuBoard {
public:
  using value_type = short;
  static constexpr value_type max_dim{ 9 };

private:
  std::array<value_type, max_dim * max_dim> m_board;

public:
  SudokuBoard();

  SudokuBoard(std::array<value_type, max_dim * max_dim> board) {
      m_board = board;
  }

  value_type get(int i, int j) const {
    return m_board[i * max_dim + j];
  }

  void set(int i, int j, value_type value) {
      m_board[i*max_dim + j] = value;
  }

  void set(int i, value_type value) {
      m_board[i] = value;
  }

  std::vector<value_type> digits_left() const;
};

#endif
