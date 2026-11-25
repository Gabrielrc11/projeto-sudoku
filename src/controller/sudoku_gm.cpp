/**
 * @file sudoku_gm.cpp
 * @brief Implementation of the Sudoku game manager.
 */

#include "sudoku_gm.hpp"

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

#include "../model/puzzle_loader.hpp"
#include "../view/sudoku_view.hpp"
#include "../controller/command_parser.hpp"
#include "../model/sudoku_board.hpp"
#include "tcolor.hpp"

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

bool SudokuGame::has_unsaved_changes() const {
    const Match & match = m_matches[m_current];

    return !(match.board == match.saved_state.board) || 
	match.history != match.saved_state.history || 
	match.checks_left != match.saved_state.checks_left ||
	match.max_checks != match.saved_state.max_checks;
}

bool SudokuGame::has_any_unsaved_changes() const {
    for (const Match& match : m_matches) {
	if (!(match.board == match.saved_state.board) || 
	    match.history != match.saved_state.history || 
	    match.checks_left != match.saved_state.checks_left ||
	    match.max_checks != match.saved_state.max_checks) {
	    return true;
	}
    }
    return false;
}

bool SudokuGame::game_over() const { 
  return m_game_state == game_state_e::QUITTING;
}

void SudokuGame::setup(const RunningOptions& run_opt) {
  if (!run_opt.input_file.empty()) {
      try {
	  auto puzzles = read_puzzles(run_opt.input_file);

	  for (const SudokuBoard& puzzle : puzzles) {
	      Match match;
	      match.board = puzzle;
	      match.max_checks = run_opt.checks_left;
	      match.checks_left = run_opt.checks_left;

	      match.saved_state.board = match.board;
	      match.saved_state.max_checks = match.max_checks;
	      match.saved_state.checks_left = match.checks_left;

	      m_matches.push_back(match);
	  }
      } catch (const std::runtime_error& error) {
	sudoku_view::print_error(error.what());
	exit(1);
      }
  }

  if (!run_opt.match.empty()) {
      if (!load_match(run_opt.match)) {
	  sudoku_view::print_error("Couldn't load the match from '" + run_opt.match + "'.");
	  exit(1);
      }

      m_game_state = game_state_e::WELCOME;
  } else if (m_matches.empty()) {
      sudoku_view::print_error("No puzzle file was provided.");
      exit(1);
  }
}

bool SudokuGame::save_match(const std::string& path) {
  std::ofstream file(path, std::ios::binary);
  if (!file.is_open()) {
    return false;
  }
  Match & match = m_matches[m_current];

  match.board.write_binary(file);
  file.write(reinterpret_cast<const char*>(&match.max_checks), sizeof(match.max_checks));
  file.write(reinterpret_cast<const char*>(&match.checks_left), sizeof(match.checks_left));

  auto n_moves = static_cast<std::uint32_t>(match.history.size());
  file.write(reinterpret_cast<const char*>(&n_moves), sizeof(n_moves));
  for (const Move& move : match.history) {
    auto type = static_cast<std::uint8_t>(move.type);
    auto row = static_cast<std::int8_t>(move.row);
    auto col = static_cast<std::int8_t>(move.col);
    file.write(reinterpret_cast<const char*>(&type), sizeof(type));
    file.write(reinterpret_cast<const char*>(&row), sizeof(row));
    file.write(reinterpret_cast<const char*>(&col), sizeof(col));
    file.write(reinterpret_cast<const char*>(&move.previous_value), sizeof(move.previous_value));
  }
  
  file.flush();

  if (!file) {
    return false;
  }

  match.saved_state.board = match.board;
  match.saved_state.history = match.history;
  match.saved_state.max_checks = match.max_checks;
  match.saved_state.checks_left = match.checks_left;

  match.save_file = path;
  match.has_save_file = true;

  return true;
}

bool SudokuGame::load_match(const std::string &path) {
    std::error_code error;
    std::uintmax_t file_size = std::filesystem::file_size(path, error);

    if (error) {
	return false;
    }

    constexpr std::uintmax_t board_size = 2ULL * SudokuBoard::max_dim * SudokuBoard::max_dim * sizeof(SudokuBoard::value_type);

    constexpr std::uintmax_t header_size = board_size + 2ULL * sizeof(short) + sizeof(std::uint32_t);

    constexpr std::uintmax_t move_size = sizeof(std::uint8_t) + 2 * sizeof(std::uint8_t) + sizeof(SudokuBoard::value_type);

    if (file_size < header_size || (file_size-header_size) % move_size != 0) {
	return false;
    }

    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
	return false;
    }

    SudokuBoard loaded_board;

    if (!loaded_board.read_binary(file)) {
	return false;
    }

    short loaded_max_checks;
    short loaded_checks_left;

    file.read(reinterpret_cast<char*>(&loaded_max_checks), sizeof(loaded_max_checks));

    file.read(reinterpret_cast<char*>(&loaded_checks_left), sizeof(loaded_checks_left));

    if (!file || loaded_max_checks < 0 || loaded_checks_left < 0 || loaded_checks_left > loaded_max_checks) {
	return false;
    }
    
    std::uint32_t n_moves;
    file.read(reinterpret_cast<char*>(&n_moves), sizeof(n_moves));

    if (!file || n_moves > 1000000 || n_moves != (file_size - header_size) / move_size) {
	return false;
    }

    std::vector<Move> loaded_history;
    loaded_history.reserve(n_moves);

    for (std::uint32_t i = 0; i < n_moves; ++i) {
	std::uint8_t type;
	std::uint8_t row;
	std::uint8_t col;
	SudokuBoard::value_type previous_value;

	file.read(reinterpret_cast<char*>(&type), sizeof(type));
	file.read(reinterpret_cast<char*>(&row), sizeof(row));
	file.read(reinterpret_cast<char*>(&col), sizeof(col));
	file.read(reinterpret_cast<char*>(&previous_value), sizeof(previous_value));

	if (!file) {
	    return false;
	}
	
	if((type != static_cast<std::uint8_t>(command_e::PLACE) &&
		    type != static_cast<std::uint8_t>(command_e::REMOVE)) ||
		row < 0 || row >= SudokuBoard::max_dim ||
		col < 0 || col >= SudokuBoard::max_dim ||
		previous_value < -9 || previous_value > 9 ||
		previous_value == 0) {
	    return false;
	}

	loaded_history.emplace_back(static_cast<command_e>(type), row, col, previous_value);
    }
    
    for (int row = 0; row < SudokuBoard::max_dim; ++row) {
	for (int col = 0; col < SudokuBoard::max_dim; ++col) {
	    auto solution = loaded_board.solution(row,col);
	    auto value = loaded_board.get(row,col);
	    
	    if (solution < 1 || solution > 9 || value < -9 || value > 9 || value == 0) {
		return false;
	    }

	    if (value < 0 && -value != solution) {
		return false;
	    }

	    if (loaded_board.is_const(row, col) && value != solution) {
		return false;
	    }
	}
    }

    Match match;

    match.board = loaded_board;
    match.max_checks = loaded_max_checks;
    match.checks_left = loaded_checks_left;
    match.history = std::move(loaded_history);
    
    match.saved_state.board = match.board;
    match.saved_state.history = match.history;
    match.saved_state.max_checks = match.max_checks;
    match.saved_state.checks_left = match.checks_left;

    match.save_file = path;
    match.has_save_file = true;

    m_matches.push_back(std::move(match));
    m_current = m_matches.size() - 1;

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
    if (!m_match_in_progress) {
	m_game_state = game_state_e::MAIN_MENU;
    } else {
	m_game_state = game_state_e::PLAYING;
    }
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

	      if (m_choice == 3) {
		  std::cout << TColor::colorize("File to load > ", TColor::YELLOW);
		  std::getline(std::cin, m_pending_file);


		  if (m_pending_file.empty()) {
		      m_msg = "No filename provided.";
		      m_choice = 0;
		  }
	      }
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
	if (has_unsaved_changes()) {
	    m_msg = "There is a match in progress. Do you really want to quit? [y/n]";
	    m_game_state = game_state_e::CONFIRMING_BACK;
	} else {
	    m_game_state = game_state_e::MAIN_MENU;
	}
    } else if (m_command.type == command_e::PLACE) {
	auto value_prev = m_matches[m_current].board.get(m_command.row, m_command.col);
	bool valid_play = m_matches[m_current].board.is_valid_play(m_command.row, m_command.col, m_command.digit);
	bool done = m_matches[m_current].board.place(m_command.row, m_command.col, m_command.digit);
	if (done) {
	    m_last_row = m_command.row;
	    m_last_col = m_command.col;
	    Move last_move(m_command.type, m_command.row, m_command.col, value_prev);
	    m_matches[m_current].history.push_back(last_move);
	    if (valid_play) {
		m_msg = "Place " + std::to_string(m_command.digit) + " at " + cell_name(m_command.row, m_command.col);
	    } else {
		m_msg = "Warning: this digit breaks the Sudoku rules: ";
		m_game_state = game_state_e::INVALID_PLAY;
	    }
	} else {
	    m_msg = "Can't place " + std::to_string(m_command.digit) + " at " + cell_name(m_command.row, m_command.col) + "(Const Cell)";
	}
    } else if (m_command.type == command_e::REMOVE) {
	auto value_prev = m_matches[m_current].board.get(m_command.row, m_command.col);
	bool done = m_matches[m_current].board.remove(m_command.row, m_command.col);
	if (done) {
	    m_last_row = m_command.row;
	    m_last_col = m_command.col;
	    Move last_move(m_command.type, m_command.row, m_command.col, value_prev);
	    m_matches[m_current].history.push_back(last_move);
	    m_msg = "Remove digit at " + cell_name(m_command.row, m_command.col);
	} else {
	    bool const_cell = m_matches[m_current].board.is_const(m_command.row, m_command.col);
	    if (const_cell) {
		m_msg = "Can't remove digit at " + cell_name(m_command.row, m_command.col) + "(Const Cell)";
	    } else {
		m_msg = "Can't remove digit at " + cell_name(m_command.row, m_command.col) + "(No digit placed)";
	    }
	}
      
    } else if (m_command.type == command_e::CHECK) {
	if (m_matches[m_current].checks_left <= 0) {
	    m_msg = "You have no checks left.";
	} else {
	    m_matches[m_current].checks_left--;
	    m_game_state = game_state_e::CHECKING;
	    m_msg = "Checking done. Press enter to continue.";
	}
    } else if (m_command.type == command_e::UNDO) {
	if (m_matches[m_current].history.empty()) {
	    m_msg = "There are no undo actions, make your move first.";
	} else {
	    Move restore = m_matches[m_current].history.back();
	    bool done = m_matches[m_current].board.undo(restore.row, restore.col, restore.previous_value);
	    if (done) {
		m_last_row = restore.row;
		m_last_col = restore.col;
		m_msg = "Undo: ";
		m_msg += (restore.previous_value < 0 ? "removing " : "replacing ");
		m_msg += "digit at " + cell_name(restore.row, restore.col);

		m_matches[m_current].history.pop_back();
	    } else {
		m_msg = "Couldn't undo the last move.";
	    }
	}
    } else if (m_command.type == command_e::FINISH) {
	if (m_matches[m_current].board.is_full()) {
	    m_msg = m_matches[m_current].board.is_solved() ? "Congratulations, you solved the puzzle!"
	                                : "Sorry, you lost. The digits in red are wrong.";
	    m_game_state = game_state_e::ENDING;
	} else {
	    m_msg = "The board must be completely filled before finishing the match.";
	}
    } else if (m_command.type == command_e::SAVE) {
	std::string target;
	if (m_command.filename.empty()) {
	    target = m_matches[m_current].has_save_file ? m_matches[m_current].save_file : next_untitled_name();
	} else {
	    target = m_command.filename;
	    bool is_current_file = m_matches[m_current].has_save_file && target == m_matches[m_current].save_file;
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
  } else if (m_game_state == game_state_e::CHECKING || m_game_state == game_state_e::INVALID_PLAY) {
    std::string input = "not_enter";
    while (!input.empty()) {
      std::getline(std::cin, input);
    }
    m_msg.clear();
    m_game_state = game_state_e::PLAYING;
  } else if (m_game_state == game_state_e::ENDING) {
    std::string input = "not_enter";
    while (!input.empty()) {
      std::getline(std::cin, input);
    }
    m_match_in_progress = false;
    m_matches[m_current].history.clear();
    m_msg.clear();

    if (m_matches.empty()) {
      m_game_state = game_state_e::QUITTING;
    } else {
      m_current = (m_current + 1) % m_matches.size();  // Next puzzle in circular order.
      m_game_state = game_state_e::MAIN_MENU;
    }
  } else if (m_game_state == game_state_e::HELPING) {
    std::string input = "not_enter";
    while (!input.empty()) {
      std::getline(std::cin, input);
    }
    m_game_state = game_state_e::MAIN_MENU;
  } else if (m_game_state == game_state_e::CONFIRMING_QUIT) {
    std::string input;
    std::getline(std::cin, input);

    if (input == "y" || input == "Y") {
      m_game_state = game_state_e::QUITTING;
    } else {
      m_msg = "Quit canceled.";
      m_game_state = game_state_e::MAIN_MENU;
    }
  } else if (m_game_state == game_state_e::CONFIRMING_SKIP || 
	  m_game_state == game_state_e::CONFIRMING_BACK) {
      bool confirming_back = m_game_state == game_state_e::CONFIRMING_BACK;
      
      std::string input;
      std::getline(std::cin, input);

      if (input == "y" || input == "Y") {
	  Match & match = m_matches[m_current];

	  match.board = match.saved_state.board;
	  match.history = match.saved_state.history;
	  match.max_checks = match.saved_state.max_checks;
	  match.checks_left = match.saved_state.checks_left;
	  
	  m_msg.clear();

	  if (confirming_back) {
	      m_game_state = game_state_e::MAIN_MENU;
	  } else {
	      if (m_current+1 == m_matches.size()) {
		  m_current = 0;
	      } else {
		  m_current++;
	      }

	      m_game_state = game_state_e::MAIN_MENU;
	  }
      } else {
	  if (confirming_back) {
	      m_msg = "Back canceled.";
	      m_game_state = game_state_e::PLAYING;
	  } else {
	      m_msg = "Skip canceled.";
	      m_game_state = game_state_e::MAIN_MENU;
	  }
      }
    }
}


void SudokuGame::update() {
  if (m_game_state == game_state_e::STARTING) {
    m_game_state = game_state_e::WELCOME;
  } else if (m_game_state == game_state_e::MAIN_MENU) {
      if (m_choice == 1) {
	      m_game_state = game_state_e::PLAYING;
      } else if (m_choice == 2) {
        if (!has_unsaved_changes()) {
            if (m_current+1 == m_matches.size()) {
                m_current = 0;
            } else {
                m_current++;
            }
        } else {
            m_msg = "Are you sure you want to discard this match?";
            m_game_state = game_state_e::CONFIRMING_SKIP;
        }
      } else if (m_choice == 3) {
	  if (load_match(m_pending_file)) {
	      m_game_state = game_state_e::PLAYING;
	      m_msg = "Match loaded successgully.";
	  } else {
	      m_msg = "Couldn't load the match from '" + m_pending_file + "'.";
	  }

	  m_pending_file.clear();
      } else if (m_choice == 4) {
	  if (has_unsaved_changes()) {
	      m_msg = "There unsaved changes. Do you really want to quit? [y/n]";
	      m_game_state = game_state_e::CONFIRMING_QUIT;
	  } else {
	      m_game_state = game_state_e::QUITTING;
	  }
      } else if (m_choice == 5) {
	  m_game_state = game_state_e::HELPING;
      }
      m_choice = 0;
  }
}

void SudokuGame::render() const {
  sudoku_view::screen_flush();
  if (m_game_state == game_state_e::WELCOME) {
    if (!m_matches[m_current].has_save_file) {
      sudoku_view::print_welcome();
    } else {
	sudoku_view::print_resume_welcome(m_matches[m_current].save_file);
    }
  } else if (m_game_state == game_state_e::MAIN_MENU) {
      sudoku_view::print_menu(m_matches[m_current].board, m_msg);
  } else if (m_game_state == game_state_e::CONFIRMING_QUIT || m_game_state == game_state_e::CONFIRMING_SKIP || m_game_state == game_state_e::CONFIRMING_BACK) {
      sudoku_view::print_confirmation(m_matches[m_current].board, m_msg);
  } else if (m_game_state == game_state_e::HELPING) {
      sudoku_view::help_mode();
  } else if (m_game_state == game_state_e::PLAYING || m_game_state == game_state_e::CONFIRMING_OVERWRITE) {
    sudoku_view::print_action(m_matches[m_current].board,
	    m_matches[m_current].board.getOriginal(), 
	    m_matches[m_current].checks_left, 
	    m_matches[m_current].save_file, 
	    m_msg, 
	    false, 
	    m_last_row, 
	    m_last_col);
  } else if (m_game_state == game_state_e::CHECKING || m_game_state == game_state_e::ENDING) {
    sudoku_view::print_action(m_matches[m_current].board,
	    m_matches[m_current].board.getOriginal(), 
	    m_matches[m_current].checks_left, 
	    m_matches[m_current].save_file, 
	    m_msg, 
	    true, 
	    m_last_row, 
	    m_last_col);
  } else if (m_game_state == game_state_e::INVALID_PLAY) {
    sudoku_view::print_action(m_matches[m_current].board,
	    m_matches[m_current].board.getOriginal(), 
	    m_matches[m_current].checks_left, 
	    m_matches[m_current].save_file, 
	    m_msg, 
	    false, 
	    m_last_row, 
	    m_last_col,
	    true);
  }
}
