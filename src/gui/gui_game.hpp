#ifndef GUI_GAME_HPP
#define GUI_GAME_HPP

/**
 * @file gui_game.hpp
 * @brief Game manager of the graphical (raylib) version of the Sudoku game.
 */

#include <cstdint>
#include <string>
#include <vector>

#include "model/sudoku_board.hpp"

/// Controls the screens, the match state and the player input of the graphical version.
class GuiGame {
public:
  /**
   * @brief Loads the puzzles that will be offered in the main menu.
   * @param puzzle_file Path of a .txt or .skp puzzle file.
   * @param max_checks How many checks the player can use in each match.
   * @throw std::runtime_error If the file can't be read or has no puzzles.
   */
  GuiGame(const std::string& puzzle_file, short max_checks);

  /// Reads mouse and keyboard input and applies it to the current screen.
  void process_events();

  /// Updates the state that doesn't depend on input (e.g. victory detection).
  void update();

  /// Draws the current screen. Must be called between BeginDrawing() and EndDrawing().
  void render() const;

  /// True when the player asked to quit the game.
  bool should_quit() const;

private:
  enum class screen_e : std::uint8_t {
    MAIN_MENU,
    PLAYING,
    VICTORY,
  };

  /// A placed or erased digit, stored so it can be undone.
  struct Move {
    int row;
    int col;
    SudokuBoard::value_type previous_value;
  };

  //=== Data members

  std::vector<SudokuBoard> m_puzzles;    //!< Puzzles offered in the main menu.
  std::size_t m_current_puzzle = 0;      //!< Puzzle shown in the main menu.
  screen_e m_screen = screen_e::MAIN_MENU;
  bool m_quit = false;

  SudokuBoard m_board;                   //!< Board of the match being played.
  std::vector<Move> m_history;           //!< Moves of the match, for undo.
  short m_max_checks;
  short m_checks_left;
  bool m_show_check = false;             //!< Show the check colors until the next move.
  int m_selected_row = -1;
  int m_selected_col = -1;
  std::string m_msg;                     //!< Message shown below the board.

  //=== Event handling per screen

  void process_menu_events();
  void process_game_events();
  void process_victory_events();

  //=== Match actions

  void start_match();
  void select_cell(int row, int col);
  void move_selection(int row_step, int col_step);
  void place_digit(int digit);
  void erase_digit();
  void undo_move();
  void use_check();

  bool has_selection() const;
};

#endif
