#include "sudoku_gm.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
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
  m_max_checks = run_opt.checks_left;
}

bool SudokuGame::save_match(const std::string& path) {
  std::ofstream file(path, std::ios::binary);
  if (!file.is_open()) {
    return false;
  }

  m_board.write_binary(file);
  file.write(reinterpret_cast<const char*>(&m_max_checks), sizeof(m_max_checks));
  file.write(reinterpret_cast<const char*>(&m_checks_left), sizeof(m_checks_left));

  auto n_moves = static_cast<std::uint32_t>(m_history.size());
  file.write(reinterpret_cast<const char*>(&n_moves), sizeof(n_moves));
  for (const Move& move : m_history) {
    auto type = static_cast<std::uint8_t>(move.type);
    auto row = static_cast<std::int8_t>(move.row);
    auto col = static_cast<std::int8_t>(move.col);
    file.write(reinterpret_cast<const char*>(&type), sizeof(type));
    file.write(reinterpret_cast<const char*>(&row), sizeof(row));
    file.write(reinterpret_cast<const char*>(&col), sizeof(col));
    file.write(reinterpret_cast<const char*>(&move.previous_value), sizeof(move.previous_value));
  }

  if (!file) {
    return false;
  }
  m_match_file = path;
  m_has_save_file = true;
  return true;
}

std::string SudokuGame::next_untitled_name() const {
  int counter = 1;
  while (true) {
    std::string number = std::to_string(counter);
    if (number.size() < 3) {
      number = std::string(3 - number.size(), '0') + number;
    }
    std::string name = "untitled_" + number + ".skm";
    if (!std::filesystem::exists(name)) {
      return name;
    }
    counter++;
  }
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
	std::string target;
	if (m_command.filename.empty()) {
	    target = m_has_save_file ? m_match_file : next_untitled_name();
	} else {
	    target = m_command.filename;
	    bool is_current_file = m_has_save_file && target == m_match_file;
	    if (!is_current_file && std::filesystem::exists(target)) {
        m_pending_file = target;
        m_msg = "File '" + target + "' already exists. Overwrite it? [y/n]";
        m_game_state = game_state_e::CONFIRMING_OVERWRITE;
        return;
	    }
	}

	if (save_match(target)) {
	    m_msg = "Match saved to '" + target + "'.";
	} else {
	    m_msg = "Couldn't save the match to '" + target + "'.";
	}
    }

  } else if (m_game_state == game_state_e::CONFIRMING_OVERWRITE) {
    std::string input;
    std::getline(std::cin, input);

    if (input == "y" || input == "Y") {
	if (save_match(m_pending_file)) {
	    m_msg = "Match saved to '" + m_pending_file + "'.";
	} else {
	    m_msg = "Couldn't save the match to '" + m_pending_file + "'.";
	}
    } else {
	m_msg = "Save canceled.";
    }
    m_pending_file.clear();
    m_game_state = game_state_e::PLAYING;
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
	      bool is_new_match = !m_match_in_progress || m_match_puzzle != m_current;
	      if (is_new_match) {
          m_board = m_puzzles[m_current];
          m_history.clear();
          m_checks_left = m_max_checks;
          m_has_save_file = false;
          m_match_file = "untitled_001.skm";
          m_match_in_progress = true;
          m_match_puzzle = m_current;
	      }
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
  } else if (m_game_state == game_state_e::PLAYING || m_game_state == game_state_e::CONFIRMING_OVERWRITE) {
    sudoku_view::print_action(m_board, m_checks_left, m_match_file, m_msg, false);
  } else if (m_game_state == game_state_e::CHECKING) {
    sudoku_view::print_action(m_board, m_checks_left, m_match_file, m_msg, true);
  }
}
