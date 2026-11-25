#ifndef SUDOKU_GAME_H
#define SUDOKU_GAME_H

/*!
 *  Sudoku game class header
 */

#include <cstdint>
#include <string>
#include <vector>

#include "../model/sudoku_board.hpp"
#include "command_parser.hpp"  // where Command is defined.
#include "module_cli.hpp"  // where RunningOptions is defined.

/// Game class representing a Life Game simulation manager.
class SudokuGame {
private:
  //=== Structs

  //!< Possible game states.
  enum class game_state_e : std::uint8_t {
    STARTING = 0,  //!< Beginning the game.
    WELCOME,
    MAIN_MENU,
    ENDING,
    HELPING,
    QUITTING,
    PLAYING,
    CHECKING,
    INVALID_PLAY,
    CONFIRMING_OVERWRITE,
    CONFIRMING_QUIT,
    CONFIRMING_BACK,
    CONFIRMING_SKIP,
    // TODO: add/modify your own game states here.
  };

  struct Move {
      command_e type;
      int row;
      int col;
      SudokuBoard::value_type previous_value;

      Move(command_e command, int _row, int _col, SudokuBoard::value_type value_prev) {
	  type = command;
	  row = _row;
	  col = _col;
	  previous_value = value_prev;
      }

      bool operator==(const Move& lhs) const {
	  return type == lhs.type && 
	      row == lhs.row && 
	      col == lhs.col && 
	      previous_value == lhs.previous_value;
      }
  };

  struct MatchState {
      SudokuBoard board;
      std::vector<Move> history;

      short max_checks = 3;
      short checks_left = 3;
  };

  struct Match {
      SudokuBoard board;
      std::vector<Move> history;

      short max_checks = 3;
      short checks_left = 3;

      MatchState saved_state;
      
      std::string save_file;
      bool has_save_file = false;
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


  int m_last_row = -1;
  int m_last_col = -1;

  bool save_match(const std::string& path);
  bool load_match(const std::string& path);

  std::string next_untitled_name() const;

public:
  SudokuGame();
  ~SudokuGame() = default;

  static void usage(const std::string& error_msg = "");
  void update();
  void process_events();
  void render() const;
  void setup(const RunningOptions&);
  bool game_over() const;
  bool has_unsaved_changes() const;
  bool has_any_unsaved_changes() const;
};  // SudokuGame class.
#endif
