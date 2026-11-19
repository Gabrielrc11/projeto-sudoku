#include "sudoku_gm.hpp"
#include "../lib/tcolor.hpp"
#include "board.hpp"
#include "module_cli.hpp"

SudokuGame::SudokuGame() {
  // TODO: edit or remove as you wish.
}

void SudokuGame::usage(const std::string& msg) { 

    if (!msg.empty())
	std::cerr << msg << "\n";

    std::cout << "Usage: sudoku [-c <num>] [-m <match_file.skm>] [-h] <input_puzzle_file.skp>\n" <<
	"\tGame option:\n" <<
	"\t\t-c <num>\tNumber of checks per game. Default = 3.\n" << 
	"\t\t-m <match.skm>\tLoads a sudoku match previously saves.\n" << 
	"\t\t-h\tPrint this help text.\n";

    exit(not msg.empty() ? 1 : 0); 
}

bool SudokuGame::game_over() {
  // TODO: modificar conforme desenvolimento.
  return true;  // Isto é apenas um Stub, modificar posteriormente.
}

void SudokuGame::process_events() {
  if (m_game_state == game_state_e::STARTING or m_game_state == game_state_e::HELPING) {
    // TODO: do something here...
  } else if (m_game_state == game_state_e::ENDING) {
    // TODO: do something here...
  }
}

void SudokuGame::read_puzzles (const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
	std::cerr << "Couldn't open " << filePath << "\n";
	exit(1);
    }

    SudokuBoard::value_type value;

    while (file >> value) {
	SudokuBoard actual_board;
	for (int i = 0; i < 81; ++i) {
	    if (i > 0 && !(file >> value)) {
		std::cerr << "Incomplete puzzle.\n";
		exit(1);
	    }
	    if (std::abs(value) == 0 || std::abs(value) > 9) {
		std::cerr << "Invalid value.\n";
		exit(1);
	    }
	    actual_board.set(i, value);
	}
	SudokuGame::m_puzzles.push_back(actual_board);
    }
    if (SudokuGame::m_puzzles.empty()){
	std::cerr << "No puzzles found...\n";
    }
}

void SudokuGame::setup(const RunningOptions& run_opt) {
    read_puzzles(run_opt.input_file);
}

void SudokuGame::update() {}

void start_message() {
    std::cout << "==================================================\n" <<
		 "  Welcome to a terminal version of Sudoku, v1.0\n" << 
		 "  Copyright (C) 2020-2026, Selan\n" <<
		 "==================================================\n\n" <<

		 "Press enter to start.\n";

    std::string input = "not_enter";
    while (input.size() != 0) {
	std::getline(std::cin, input);
    }
}

void SudokuGame::render() const {
    start_message();
    SudokuBoard board(SudokuGame::m_puzzles[0]);
    board.print();
}
