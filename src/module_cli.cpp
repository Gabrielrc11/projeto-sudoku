#include <filesystem>
#include "sudoku_gm.hpp"

/// Returns a Running Options object filled in with the arguments passed via CLI.
RunningOptions parse_cli_arguments(int argc, char** argv) {
  RunningOptions run_opt;
  for (int i = 1; i < argc; ++i) {
      std::string param = argv[i];
    
      if (param == "-h") {
	  SudokuGame::usage();
      } else if (param == "-c") {
	  if (i+1 >= argc) {
	      SudokuGame::usage("Error: Missing argument for -c.");
	  }
	  param = argv[++i];
	  try {
	      int number = std::stoi(param);
	      if (number < 0) {
		  SudokuGame::usage("Error: Number of checks must be a positive int");
	      }
	      run_opt.checks_left = number;
	  } catch (const std::exception&) {
	      SudokuGame::usage("Error: Number of checks must be a positive int");
	  }
      } else if (param == "-m") {
	  if (i+1 >= argc) {
	      SudokuGame::usage("Error: Missing argument for -m.");
	  }
	  param = argv[++i];
	  std::string file_extension = std::filesystem::path(param).extension();
	  if (file_extension != ".skm" && file_extension != ".txt") {
	      SudokuGame::usage("Error: Match file extension must be .skm");
	  }
	  run_opt.match = param;
      } else if (param[0] == '-') {
	  SudokuGame::usage("Error: Invalid option: " + param);
      } else {
	  std::string file_extension = std::filesystem::path(param).extension();
	  if (file_extension != ".skp" && file_extension != ".txt") {
	      SudokuGame::usage("Error: Match file extension must be .skp");
	  }
	  run_opt.input_file = param;
      }
  }
  return run_opt;
}
