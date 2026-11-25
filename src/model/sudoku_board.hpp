/**
 * @file sudoku_board.hpp
 * @brief Sudoku board (Model).
 */

#ifndef SUDOKU_BOARD_H
#define SUDOKU_BOARD_H

#include <algorithm>
#include <cstdlib>
#include <vector>
#include <fstream>
#include <istream>
#include <ostream>
#include <array>

/**
 * @brief Values of a 9x9 Sudoku board.
 */
class SudokuBoard {
public:
  using value_type = short;                   //!< Type of a cell value.
  static constexpr value_type max_dim{ 9 };   //!< Number of rows and columns.

private:
  std::array<value_type, max_dim * max_dim> m_original;  //!< Original puzzle values.
  std::array<value_type, max_dim * max_dim> m_board;     //!< Current cell values.

public:
  /// Creates an empty board (every cell is 0).
  SudokuBoard();

  /**
   * @brief Copy constructor.
   * @param board Board to copy.
   */
  SudokuBoard(const SudokuBoard& board) {
      m_original = board.m_original;
      m_board = board.m_board;
  }

  /**
   * @brief Returns the current value of a cell.
   * @param i Row index in [0,8].
   * @param j Column index in [0,8].
   * @return The cell value, or 0 if the position is out of the board.
   */
  value_type get(int i, int j) const {
      if (i >= 0 && i < 9 && j >= 0 && j < 9) {
	return m_board[i * max_dim + j];
      }
      return 0;
  }

  /**
   * @brief Sets both the original and the current value of a cell.
   * @param i Row index in [0,8].
   * @param j Column index in [0,8].
   * @param value Puzzle value (positive = given, negative = hidden).
   */
  void set(int i, int j, value_type value) {
      if (i >= 0 && i < 9 && j >= 0 && j < 9) {
	  m_original[i*max_dim + j] = value;
	  m_board[i*max_dim + j] = value;
      }
  }

  /**
   * @brief Sets both the original and the current value of a cell.
   * @param i Linear cell index in [0,80] (row-major).
   * @param value Puzzle value (positive = given, negative = hidden).
   */
  void set(int i, value_type value) {
      if (i >= 0 && i < 81) {
	  m_original[i] = value;
	  m_board[i] = value;
      }
  }

  /**
   * @brief Tells whether a cell is given by the puzzle and can't be changed.
   * @param row Row index in [0,8].
   * @param col Column index in [0,8].
   * @return true if the cell is constant.
   */
  bool is_const(int row, int col) const {
      return m_original[row*max_dim + col] > 0;
  }

  /**
   * @brief Returns the correct digit of a cell.
   * @param row Row index in [0,8].
   * @param col Column index in [0,8].
   * @return The solution digit in [1,9].
   */
  value_type solution(int row, int col) const {
      return std::abs(m_original[row * max_dim + col]);
  }

  /**
   * @brief Tells whether a cell holds its solution digit.
   * @param row Row index in [0,8].
   * @param col Column index in [0,8].
   * @return true if the current value matches the solution.
   */
  bool is_correct(int row, int col) const {
      return m_board[row * max_dim + col] == solution(row, col);
  }

  /**
   * @brief Places a digit in a cell.
   * @param row Row index in [0,8].
   * @param col Column index in [0,8].
   * @param value Digit in [1,9].
   * @return false if the position is invalid or the cell is constant.
   */
  bool place(int row, int col, int value);

  /**
   * @brief Tells whether a digit can be placed without breaking the Sudoku rules.
   * @param row Row index in [0,8].
   * @param col Column index in [0,8].
   * @param digit Digit in [1,9].
   * @return false if the digit already appears in the same row, column or 3x3 region.
   */
  bool is_valid_play(int row, int col, value_type digit) const;

  /**
   * @brief Restores the value a cell had before a move.
   * @param row Row index in [0,8].
   * @param col Column index in [0,8].
   * @param value Value the cell had before the move.
   * @return false if the position is invalid.
   */
  bool undo(int row, int col, int value);

  /**
   * @brief Removes the digit placed by the player in a cell.
   * @param row Row index in [0,8].
   * @param col Column index in [0,8].
   * @return false if the position is invalid, the cell is constant or it is empty.
   */
  bool remove(int row, int col);

  /**
   * @brief Lists the digits that still don't appear 9 times on the board.
   * @return The digits left, in increasing order.
   */
  std::vector<value_type> digits_left() const;

  /// Returns true when every cell of the board holds a digit.
  bool is_full() const;

  /// Returns true when every cell matches the puzzle solution.
  bool is_solved() const;

  /**
   * @brief Writes the original and the current values in binary form.
   * @param out Output stream.
   */
  void write_binary(std::ostream& out) const;

  /**
   * @brief Reads the original and the current values in binary form.
   *
   * The board is only changed if both arrays are read successfully.
   *
   * @param in Input stream.
   * @return false if the stream ended or failed before both arrays were read.
   */
  bool read_binary(std::istream& in);

  /// Returns the original puzzle values.
  std::array<value_type, max_dim*max_dim> getOriginal() const;

  /**
   * @brief Compares two boards.
   * @param lhs Board to compare with.
   * @return true if both the original and the current values are equal.
   */
  bool operator==(const SudokuBoard& lhs) const {
      return m_original == lhs.m_original && m_board == lhs.m_board;
  }

};

#endif
