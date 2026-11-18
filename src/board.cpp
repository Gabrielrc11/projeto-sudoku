#include "board.hpp"

#include <algorithm>
#include <iostream>

SudokuBoard::SudokuBoard() {
  // Empty board.
  std::fill(m_board.begin(), m_board.end(), 0);
}

void SudokuBoard::print() const {
  std::cout << "    1 2 3   4 5 6   7 8 9\n"
            << "  +-------+-------+-------+\n";

  for (int i = 0; i < max_dim; i++) {
    if (i > 0 && i % 3 == 0) {
      std::cout << "  |-------+-------+-------|\n";
    }

    std::cout << static_cast<char>('A' + i) << " "; // Sum ASCII value of 'A' to the row index to get the next letter.

    for (int j = 0; j < max_dim; j++) {
      if (j % 3 == 0) {
        std::cout << "| ";
      }

      value_type value{ get(i, j) };
      
      if (value > 0) {
        std::cout << value << " ";
      } else {
        std::cout << "  ";
      }
    }
    std::cout << "|\n";
  }
  std::cout << "  +-------+-------+-------+\n";
}
