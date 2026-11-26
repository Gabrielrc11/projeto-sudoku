#ifndef GUI_GAME_HPP
#define GUI_GAME_HPP

/**
 * @file gui_game.hpp
 * @brief Game manager of the graphical (raylib) version of the Sudoku game.
 */

#include <cstdint>
#include <string>
#include <vector>

#include "model/match_io.hpp"
#include "model/sudoku_board.hpp"

/// Controls the screens, the match state and the player input of the graphical version.
class GuiGame {
public:
  /**
   * @brief Loads the puzzles that will be offered in the main menu.
   * @param puzzle_file Path of a .txt or .skp puzzle file.
   * @param max_checks How many checks the player can use in each new match.
   * @throw std::runtime_error If the file can't be read or has no puzzles.
   */
  GuiGame(const std::string& puzzle_file, short max_checks);

  /**
   * @brief Loads a saved match (.skm) and starts playing it.
   * @return false if the file can't be read or is invalid.
   */
  bool load_match(const std::string& path);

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
    LOADING,               //!< Choosing a saved match to load.
    PLAYING,
    SAVING,                //!< Typing the file name in the save dialog.
    CONFIRMING_OVERWRITE,  //!< The chosen save file already exists.
    CONFIRMING_DISCARD,    //!< Leaving a match with unsaved changes.
    VICTORY,
  };

  /// What to do after the player agrees to discard the unsaved changes.
  enum class after_discard_e : std::uint8_t {
    GO_TO_MENU,
    QUIT,
  };

  //=== Data members

  std::vector<SudokuBoard> m_puzzles;    //!< Puzzles offered in the main menu.
  std::size_t m_current_puzzle = 0;      //!< Puzzle shown in the main menu.
  screen_e m_screen = screen_e::MAIN_MENU;
  bool m_quit = false;
  short m_max_checks;                    //!< Checks given to each new match.

  MatchData m_match;                     //!< Match being played (board, checks and history).
  MatchData m_saved_match;               //!< Match as it was when last saved, loaded or started.
  std::string m_save_file;               //!< File of the match (empty = never saved).
  bool m_show_check = false;             //!< Show the check colors until the next move.
  int m_selected_row = -1;
  int m_selected_col = -1;
  std::string m_msg;                     //!< Message shown below the board.

  std::string m_typed_text;              //!< Text field of the save dialog and the load screen.
  std::string m_dialog_msg;              //!< Error message of the save dialog and the load screen.
  std::vector<std::string> m_match_files;  //!< .skm files listed in the load screen.
  std::size_t m_first_visible_file = 0;  //!< Scroll position of the load screen list.
  after_discard_e m_after_discard = after_discard_e::GO_TO_MENU;

  //=== Event handling per screen

  void process_menu_events();
  void process_loading_events();
  void process_game_events();
  void process_saving_events();
  void process_overwrite_events();
  void process_discard_events();
  void process_victory_events();

  //=== Match actions

  void start_match();
  void select_cell(int row, int col);
  void move_selection(int row_step, int col_step);
  void place_digit(int digit);
  void erase_digit();
  void undo_move();
  void use_check();

  //=== Saving, loading and leaving

  void open_save_dialog();
  void confirm_save();
  void save_to(const std::string& path);
  void open_load_screen();
  void leave_match();
  void request_quit();

  bool has_selection() const;
  bool has_unsaved_changes() const;
  bool is_in_match() const;
  void draw_current_match() const;
};

#endif
