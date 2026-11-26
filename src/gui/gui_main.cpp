/**
 * @file gui_main.cpp
 * @brief Entry point of the graphical (raylib) version of the Sudoku game.
 *
 * Usage: sudoku_gui [-c <checks>] [-m <match.skm>] [puzzle_file]
 *   -c <checks>    checks available in each new match (default: 3)
 *   -m <match>     saved match (.skm) to open right away
 *   puzzle_file    .txt or .skp file with the puzzles (default: data/puzzles.txt)
 */

#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

#include "raylib.h"
#include "gui_game.hpp"
#include "gui_view.hpp"

namespace {

struct GuiOptions {
  std::string puzzle_file = "data/puzzles.txt";
  std::string match_file;  //!< Empty = start in the main menu.
  short max_checks = 3;
};

void print_usage(const std::string& error_msg) {
  if (!error_msg.empty()) {
    std::cerr << "Error: " << error_msg << "\n\n";
  }
  std::cerr << "Usage: sudoku_gui [-c <checks>] [-m <match.skm>] [puzzle_file]\n"
            << "  -c <checks>   checks available in each new match (default: 3)\n"
            << "  -m <match>    saved match (.skm) to open right away\n"
            << "  puzzle_file   .txt or .skp puzzle file (default: data/puzzles.txt)\n";
}

/// Reads the command line; returns false (and fills @p error_msg) if it is invalid.
bool parse_arguments(int argc, char** argv, GuiOptions& options, std::string& error_msg) {
  for (int i = 1; i < argc; ++i) {
    std::string param = argv[i];

    if (param == "-c" || param == "-m") {
      if (i + 1 >= argc) {
        error_msg = "Missing argument for " + param + ".";
        return false;
      }
      std::string value = argv[++i];

      if (param == "-c") {
        try {
          int checks = std::stoi(value);
          if (checks <= 0) {
            throw std::invalid_argument("not positive");
          }
          options.max_checks = static_cast<short>(checks);
        } catch (const std::exception&) {
          error_msg = "Number of checks must be a positive int.";
          return false;
        }
      } else {
        if (std::filesystem::path(value).extension() != ".skm") {
          error_msg = "Match file extension must be .skm.";
          return false;
        }
        options.match_file = value;
      }
    } else if (param == "-h") {
      return false;
    } else if (!param.empty() && param[0] == '-') {
      error_msg = "Invalid option: " + param;
      return false;
    } else {
      options.puzzle_file = param;
    }
  }
  return true;
}

}  // namespace

int main(int argc, char** argv) {
  GuiOptions options;
  std::string error_msg;
  if (!parse_arguments(argc, argv, options, error_msg)) {
    print_usage(error_msg);
    return error_msg.empty() ? EXIT_SUCCESS : EXIT_FAILURE;
  }

  try {
    GuiGame game(options.puzzle_file, options.max_checks);

    if (!options.match_file.empty() && !game.load_match(options.match_file)) {
      std::cerr << "Error: Couldn't load the match from '" << options.match_file << "'.\n";
      return EXIT_FAILURE;
    }

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(gui_view::window_width, gui_view::window_height, "Sudoku");
    SetExitKey(KEY_NULL);  // ESC must not close the window by accident.
    SetTargetFPS(60);

    // The Game Loop (same architecture as the terminal version).
    // Closing the window is handled by GuiGame, so it can ask about unsaved changes.
    while (!game.should_quit()) {
      game.process_events();
      game.update();

      BeginDrawing();
      game.render();
      EndDrawing();
    }

    CloseWindow();
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
