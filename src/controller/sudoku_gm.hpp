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
    // TODO: add/modify your own game states here.
  };

  //=== Data members

  game_state_e m_game_state;           //!< Current game state.
  std::vector<SudokuBoard> m_puzzles;  //!< List of valid puzzles to be offered to player.

  std::size_t m_current = 0;	//!< Index of the actual puzzle in the main menu.
  int m_choice = 0;		//!< Option typed by the user (0 = none).
  std::string m_msg;		//!< Text shown in the MSG field.
  short m_checks_left = 3;	//!< Number of checks the player can still use.
  std::string m_match_file = "untitled";	//!< File where the current match is saved.
  Command m_command;		//!< Last command typed in the action screen.

public:
  SudokuGame();
  ~SudokuGame() = default;

  static void usage(const std::string& error_msg = "");
  void update();
  void process_events();
  void render() const;
  void setup(const RunningOptions&);
  bool game_over() const;
};  // SudokuGame class.
#endif
