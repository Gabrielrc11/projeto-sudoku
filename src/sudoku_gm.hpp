#ifndef SUDOKU_GAME_H
#define SUDOKU_GAME_H

/*!
 *  Sudoku game class header.
 */

#include <cstdint>
#include <string>
#include <vector>
#include <iostream>

#include "board.hpp"
#include "module_cli.hpp"  // where RunningOptions is defined.

/// Game class representing a Life Game simulation manager.
class SudokuGame {
private:
  //=== Structs

  //!< Possible game states.
  enum class game_state_e : std::uint8_t {
    STARTING = 0,  //!< Beginning the game.
    ENDING,
    HELPING,
    QUITTING,
    PLAYING,
    // TODO: add/modify your own game states here.
  };

  //=== Data members

  game_state_e m_game_state;           //!< Current game state.
  std::vector<SudokuBoard> m_puzzles;  //!< List of valid puzzles to be offered to player.

public:
  SudokuGame();
  ~SudokuGame() = default;

  static void usage(const std::string& error_msg = "");
  void update();
  void process_events();
  void read_puzzles (const std::string& filePath);
  void render() const;
  void setup(const RunningOptions&);
  bool game_over();
};  // SudokuGame class.
#endif
