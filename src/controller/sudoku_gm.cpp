#include "sudoku_gm.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include "../model/puzzle_loader.hpp"
#include "../view/sudoku_view.hpp"
#include "../controller/command_parser.hpp"
#include "../model/sudoku_board.hpp"

namespace {

/// Returns the cell name used in the board, e.g. row 2, col 4 -> "C5".
std::string cell_name(int row, int col) {
  return std::string(1, static_cast<char>('A' + row)) + std::to_string(col + 1);
}

}  // namespace

SudokuGame::SudokuGame() : m_game_state{ game_state_e::STARTING } {}

void SudokuGame::usage(const std::string& msg) {
  sudoku_view::print_usage(msg);
  exit(not msg.empty() ? 1 : 0);
}

bool SudokuGame::game_over() const { 
  return m_game_state == game_state_e::QUITTING;
}

void SudokuGame::setup(const RunningOptions& run_opt) {
  try {
    m_puzzles = read_puzzles(run_opt.input_file);
  } catch (const std::runtime_error& error) {
    sudoku_view::print_error(error.what());
    exit(1);
  }
  m_checks_left = run_opt.checks_left;
}

void SudokuGame::process_events() {
  if (m_game_state == game_state_e::WELCOME) {
    std::string input = "not_enter";
    while (!input.empty()) {
      std::getline(std::cin, input);
    }
    m_game_state = game_state_e::MAIN_MENU;
  } else if (m_game_state == game_state_e::MAIN_MENU) {
      m_msg.clear();
      std::string input;
      std::getline(std::cin, input);

      m_choice = 0;
      try {
	  std::size_t pos;
	  int option = std::stoi(input, &pos);
	  if (pos != input.size() || option < 1 || option > 5) {
	      m_msg = "Invalid option. Choose a number from 1 to 5.";
	  } else {
	      m_choice = option;
	  }
      } catch (const std::exception&) {
	  m_msg = "Invalid option. Choose a number from 1 to 5.";
      }
  } else if (m_game_state == game_state_e::PLAYING) {
    m_msg.clear();
    std::string input;
    std::getline(std::cin, input);
    m_command = parse_command(input, m_msg);

    if (m_command.type == command_e::BACK) {
	m_game_state = game_state_e::MAIN_MENU; 
    } else if (m_command.type == command_e::PLACE) {
	auto value_prev = m_board.get(m_command.row, m_command.col);
	bool done = m_board.place(m_command.row, m_command.col, m_command.digit);
	if (done) {
	    Move last_move(m_command.type, m_command.row, m_command.col, value_prev);
	    m_history.push_back(last_move);
	    m_msg = "Place " + std::to_string(m_command.digit) + " at " + cell_name(m_command.row, m_command.col);
	} else {
	    m_msg = "Can't place " + std::to_string(m_command.digit) + " at " + cell_name(m_command.row, m_command.col) + "(Const Cell)";
	}
    } else if (m_command.type == command_e::REMOVE) {
	auto value_prev = m_board.get(m_command.row, m_command.col);
	bool done = m_board.remove(m_command.row, m_command.col);
	if (done) {
	    Move last_move(m_command.type, m_command.row, m_command.col, value_prev);
	    m_history.push_back(last_move);
	    m_msg = "Remove digit at " + cell_name(m_command.row, m_command.col);
	} else {
	    bool const_cell = m_board.is_const(m_command.row, m_command.col);
	    if (const_cell) {
		m_msg = "Can't remove digit at " + cell_name(m_command.row, m_command.col) + "(Const Cell)";
	    } else {
		m_msg = "Can't remove digit at " + cell_name(m_command.row, m_command.col) + "(No digit placed)";
	    }
	}
      
    } else if (m_command.type == command_e::CHECK) {
	if (m_checks_left <= 0) {
	    m_msg = "You have no checks left.";
	} else {
	    m_checks_left--;
	    m_game_state = game_state_e::CHECKING;
	    m_msg = "Checking done. Press enter to continue.";
	}
    } else if (m_command.type == command_e::UNDO) {
	if (m_history.empty()) {
	    m_msg = "There are no undo actions, make your move first.";
	} else {
	    Move restore = m_history.back();
	    bool done = m_board.undo(restore.row, restore.col, restore.previous_value);
	    if (done) {
		m_msg = "Undo: ";
		m_msg += (restore.previous_value < 0 ? "removing " : "replacing ");
		m_msg += "digit at " + cell_name(restore.row, restore.col);

		m_history.pop_back();
	    } else {
		m_msg = "Couldn't undo the last move.";
	    }
	}

    } else if (m_command.type == command_e::SAVE) {
      //m_msg = "Save to '" + (m_command.filename.empty() ? m_match_file : m_command.filename);
      
    }

  } else if (m_game_state == game_state_e::CHECKING) {
    std::string input = "not_enter";
    while (!input.empty()) {
      std::getline(std::cin, input);
    }
    m_msg.clear();
    m_game_state = game_state_e::PLAYING;
  } else if (m_game_state == game_state_e::HELPING) {
    std::string input = "not_enter";
    while (!input.empty()) {
      std::getline(std::cin, input);
    }
    m_game_state = game_state_e::MAIN_MENU;
  }
}


void SudokuGame::update() {
  if (m_game_state == game_state_e::STARTING) {
    m_game_state = game_state_e::WELCOME;
  } else if (m_game_state == game_state_e::MAIN_MENU) {
      if (m_choice == 1) {
	      m_game_state = game_state_e::PLAYING;
	      m_board = m_puzzles[m_current];
	      m_history.clear();
      } else if (m_choice == 2) {
	  if (m_current+1 == m_puzzles.size()) {
	      m_current = 0;
	  } else {
	      m_current++;
	  }
      } else if (m_choice == 3) {
      } else if (m_choice == 4) {
	  m_game_state = game_state_e::QUITTING;
      } else if (m_choice == 5) {
	  m_game_state = game_state_e::HELPING;
      }
      m_choice = 0;
  }
}

void SudokuGame::render() const {
  sudoku_view::screen_flush();
  if (m_game_state == game_state_e::WELCOME) {
    sudoku_view::print_welcome();
  } else if (m_game_state == game_state_e::MAIN_MENU) {
      sudoku_view::print_menu(m_puzzles[m_current], m_msg);
  } else if (m_game_state == game_state_e::HELPING) {
      sudoku_view::help_mode();
  } else if (m_game_state == game_state_e::PLAYING) {
    sudoku_view::print_action(m_board, m_checks_left, m_match_file, m_msg, false);
  } else if (m_game_state == game_state_e::CHECKING) {
    sudoku_view::print_action(m_board, m_checks_left, m_match_file, m_msg, true);
  }
}
