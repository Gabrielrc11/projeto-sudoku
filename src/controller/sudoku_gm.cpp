#include "sudoku_gm.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include "model/puzzle_loader.hpp"
#include "view/sudoku_view.hpp"

SudokuGame::SudokuGame() : m_game_state{ game_state_e::STARTING } {}

void SudokuGame::usage(const std::string& msg) {
  sudoku_view::print_usage(msg);
  exit(not msg.empty() ? 1 : 0);
}

bool SudokuGame::game_over() const { 
  return m_game_state == game_state_e::QUITTING;
}

void SudokuGame::process_events() {
  if (m_game_state == game_state_e::WELCOME) {
    std::string input = "not_enter";
    while (!input.empty()) {
      std::getline(std::cin, input);
    }
  }
}

void SudokuGame::setup(const RunningOptions& run_opt) {
  try {
    m_puzzles = read_puzzles(run_opt.input_file);
  } catch (const std::runtime_error& error) {
    sudoku_view::print_error(error.what());
    exit(1);
  }
}

void SudokuGame::update() {
  if (m_game_state == game_state_e::STARTING) {
    m_game_state = game_state_e::WELCOME;
  } else if (m_game_state == game_state_e::WELCOME) {
    m_game_state = game_state_e::PLAYING;
  } else if (m_game_state == game_state_e::PLAYING) {
    m_game_state = game_state_e::QUITTING;
  }
}

void SudokuGame::render() const {
  if (m_game_state == game_state_e::WELCOME) {
    sudoku_view::print_welcome();
  } else if (m_game_state == game_state_e::PLAYING) {
    sudoku_view::print_board(m_puzzles.front());
  }
}
