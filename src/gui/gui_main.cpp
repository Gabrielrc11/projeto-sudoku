/**
 * @file gui_main.cpp
 * @brief Entry point of the graphical (raylib) version of the Sudoku game.
 *
 * Usage: sudoku_gui [puzzle_file] [max_checks]
 *   puzzle_file  .txt or .skp file with the puzzles (default: data/puzzles.txt)
 *   max_checks   checks available in each match (default: 3)
 */

#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

#include "raylib.h"
#include "gui_game.hpp"
#include "gui_view.hpp"

int main(int argc, char** argv) {
  std::string puzzle_file = argc > 1 ? argv[1] : "data/puzzles.txt";
  short max_checks = 3;

  try {
    if (argc > 2) {
      max_checks = static_cast<short>(std::stoi(argv[2]));
    }
    if (max_checks < 0) {
      throw std::invalid_argument("negative");
    }
  } catch (const std::exception&) {
    std::cerr << "Invalid number of checks: " << argv[2] << '\n';
    return EXIT_FAILURE;
  }

  try {
    GuiGame game(puzzle_file, max_checks);

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(gui_view::window_width, gui_view::window_height, "Sudoku");
    SetExitKey(KEY_NULL);  // ESC must not close the window by accident.
    SetTargetFPS(60);

    // The Game Loop (same architecture as the terminal version).
    while (!WindowShouldClose() && !game.should_quit()) {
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
