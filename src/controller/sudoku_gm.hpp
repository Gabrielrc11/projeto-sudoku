/**
 * @file sudoku_gm.hpp
 * @brief Sudoku game class header.
 */

#ifndef SUDOKU_GAME_H
#define SUDOKU_GAME_H

#include <cstdint>
#include <string>
#include <vector>

#include "../model/sudoku_board.hpp"
#include "command_parser.hpp"  // where Command is defined.
#include "module_cli.hpp"  // where RunningOptions is defined.

/**
 * @brief Sudoku game manager (Controller).
 *
 * Runs a state machine driven by the game loop:
 * process_events() reads the input, update() changes the state
 * and render() draws the current screen.
 */
class SudokuGame {
private:
  //=== Structs

  /// Possible game states.
  enum class game_state_e : std::uint8_t {
    STARTING = 0,          //!< Beginning the game.
    WELCOME,               //!< Showing the welcome screen.
    MAIN_MENU,             //!< Showing the main menu.
    ENDING,                //!< Showing the result of a finished match.
    HELPING,               //!< Showing the help screen.
    QUITTING,              //!< Leaving the game.
    PLAYING,               //!< Reading commands in the action screen.
    CHECKING,              //!< Showing the result of a check.
    INVALID_PLAY,          //!< Warning that the last move breaks the rules.
    CONFIRMING_OVERWRITE,  //!< Asking to overwrite an existing file.
    CONFIRMING_QUIT,       //!< Asking to quit with unsaved changes.
    CONFIRMING_BACK,       //!< Asking to go back to the menu with unsaved changes.
    CONFIRMING_SKIP,       //!< Asking to discard the match and go to the next puzzle.
    // TODO: add/modify your own game states here.
  };

  /// A move made by the player, kept so it can be undone.
  struct Move {
      command_e type;                          //!< Kind of move (PLACE or REMOVE).
      int row;                                 //!< Row of the changed cell.
      int col;                                 //!< Column of the changed cell.
      SudokuBoard::value_type previous_value;  //!< Cell value before the move.

      /**
       * @brief Creates a move.
       * @param command Kind of move.
       * @param _row Row of the changed cell.
       * @param _col Column of the changed cell.
       * @param value_prev Cell value before the move.
       */
      Move(command_e command, int _row, int _col, SudokuBoard::value_type value_prev) {
	  type = command;
	  row = _row;
	  col = _col;
	  previous_value = value_prev;
      }

      /// Returns true if both moves have the same fields.
      bool operator==(const Move& lhs) const {
	  return type == lhs.type &&
	      row == lhs.row &&
	      col == lhs.col &&
	      previous_value == lhs.previous_value;
      }
  };

  /// Snapshot of a match, used to detect unsaved changes.
  struct MatchState {
      SudokuBoard board;          //!< Board at the snapshot.
      std::vector<Move> history;  //!< Moves made until the snapshot.

      short max_checks = 3;       //!< Maximum number of checks.
      short checks_left = 3;      //!< Checks left at the snapshot.
  };

  /// A match: a puzzle and the progress the player made on it.
  struct Match {
      SudokuBoard board;          //!< Current board.
      std::vector<Move> history;  //!< Moves made, used by undo.

      short max_checks = 3;       //!< Maximum number of checks.
      short checks_left = 3;      //!< Checks the player still has.

      MatchState saved_state;     //!< State at the last save (or at the start).

      std::string save_file;      //!< File where the match was saved.
      bool has_save_file = false; //!< True if the match was saved or loaded from a file.
  };

  //=== Data members

  game_state_e m_game_state;           //!< Current game state.
  std::vector<Match> m_matches;  //!< List of valid puzzles to be offered to player.

  std::size_t m_current = 0;	//!< Index of the actual puzzle in the main menu.
  int m_choice = 0;		//!< Option typed by the user (0 = none).
  std::string m_msg;		//!< Text shown in the MSG field.
  std::string m_pending_file;	//!< File waiting for overwrite confirmation.
  bool m_match_in_progress = false;	//!< True while there is a match that can be resumed.
  std::size_t m_match_puzzle = 0;	//!< Index of the puzzle used by the match in progress.
  Command m_command;		//!< Last command typed in the action screen.


  int m_last_row = -1;  //!< Row of the last changed cell (-1 for none).
  int m_last_col = -1;  //!< Column of the last changed cell (-1 for none).

  /**
   * @brief Saves the current match to a binary file (.skm).
   * @param path Path of the file.
   * @return false if the file couldn't be written.
   */
  bool save_match(const std::string& path);

  /**
   * @brief Loads a match from a binary file (.skm) and makes it the current one.
   * @param path Path of the file.
   * @return false if the file can't be read or holds invalid data.
   */
  bool load_match(const std::string& path);

  /**
   * @brief Returns the first free name in the form `untitled_NNN.skm`.
   * @return A file name that doesn't exist yet.
   */
  std::string next_untitled_name() const;

public:
  /// Creates the game in the STARTING state.
  SudokuGame();
  /// Default destructor.
  ~SudokuGame() = default;

  /**
   * @brief Prints the usage text and ends the program.
   * @param error_msg Error printed before the text; when not empty, the exit code is 1.
   */
  static void usage(const std::string& error_msg = "");

  /// Changes the game state based on the last input.
  void update();

  /// Reads and handles the player input for the current state.
  void process_events();

  /// Draws the screen of the current state.
  void render() const;

  /**
   * @brief Prepares the game: loads the puzzles and, if given, the saved match.
   *
   * Ends the program if the files can't be loaded or no puzzle is available.
   *
   * @param run_opt Options read from the command line.
   */
  void setup(const RunningOptions& run_opt);

  /// Returns true when the player chose to quit.
  bool game_over() const;

  /// Returns true if the current match changed since the last save.
  bool has_unsaved_changes() const;

  /// Returns true if any match changed since its last save.
  bool has_any_unsaved_changes() const;
};  // SudokuGame class.
#endif
