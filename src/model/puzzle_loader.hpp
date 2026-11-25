/**
 * @file puzzle_loader.hpp
 * @brief Loading of Sudoku puzzles from files.
 */

#ifndef PUZZLE_LOADER_HPP
#define PUZZLE_LOADER_HPP

#include "sudoku_board.hpp"

/**
 * @brief Reads every puzzle stored in a file.
 *
 * @param file_path Path of the puzzle file.
 * @return The puzzles read, in file order.
 * @throw std::runtime_error If the file can't be opened, has an unsupported
 *        extension, has invalid values or holds no puzzle.
 */
std::vector<SudokuBoard> read_puzzles(const std::string& file_path);

#endif