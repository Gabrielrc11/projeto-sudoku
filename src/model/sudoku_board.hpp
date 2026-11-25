#ifndef SUDOKU_BOARD_H
#define SUDOKU_BOARD_H

/*!
 * Sudoku board.
 */

/// This class stores values for a 9x9 Sudoku board.
#include <algorithm>
#include <cstdlib>
#include <vector>
#include <fstream>
#include <istream>
#include <ostream>
#include <array>
class SudokuBoard {
public:
  using value_type = short;
  static constexpr value_type max_dim{ 9 };

private:
  std::array<value_type, max_dim * max_dim> m_original;
  std::array<value_type, max_dim * max_dim> m_board;

public:
  SudokuBoard();

  SudokuBoard(const SudokuBoard& board) {
      m_original = board.m_original;
      m_board = board.m_board;
  }
  
  value_type get(int i, int j) const {
      if (i >= 0 && i < 9 && j >= 0 && j < 9) {
	return m_board[i * max_dim + j];
      }
      return 0;
  }

  void set(int i, int j, value_type value) {
      if (i >= 0 && i < 9 && j >= 0 && j < 9) {
	  m_original[i*max_dim + j] = value;
	  m_board[i*max_dim + j] = value;
      }
  }

  void set(int i, value_type value) {
      if (i >= 0 && i < 81) {
	  m_original[i] = value;
	  m_board[i] = value;
      }
  }

  bool is_const(int row, int col) const {
      return m_original[row*max_dim + col] > 0;
  }

  value_type solution(int row, int col) const {
      return std::abs(m_original[row * max_dim + col]);
  }

  bool is_correct(int row, int col) const {
      return m_board[row * max_dim + col] == solution(row, col);
  }

  bool place(int row, int col, int value);

  bool is_valid_play(int row, int col, value_type digit) const;

  bool undo(int row, int col, int value);

  bool remove(int row, int col);

  std::vector<value_type> digits_left() const;

  /// Returns true when every cell of the board holds a digit.
  bool is_full() const;

  /// Returns true when every cell matches the puzzle solution.
  bool is_solved() const;

  void write_binary(std::ostream& out) const;

  bool read_binary(std::istream& in);

  std::array<value_type, max_dim*max_dim> getOriginal() const;

  bool operator==(const SudokuBoard& lhs) const {
      return m_original == lhs.m_original && m_board == lhs.m_board;
  }

};

#endif
