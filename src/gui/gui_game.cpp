/**
 * @file gui_game.cpp
 * @brief Implementation of the game manager of the graphical version.
 */

#include "gui_game.hpp"

#include <stdexcept>

#include "raylib.h"
#include "gui_view.hpp"
#include "model/puzzle_loader.hpp"

using gui_view::button_e;

namespace {

/// True on the frame the left mouse button was pressed over @p button.
bool clicked(button_e button) {
  return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
         CheckCollisionPointRec(GetMousePosition(), gui_view::button_rect(button));
}

/// True when the key was pressed now or is being held down (auto-repeat).
bool pressed_or_repeated(int key) {
  return IsKeyPressed(key) || IsKeyPressedRepeat(key);
}

/// Returns the digit (1-9) typed in this frame, or 0 if none.
int typed_digit() {
  for (int digit = 1; digit <= SudokuBoard::max_dim; digit++) {
    if (IsKeyPressed(KEY_ONE + digit - 1) || IsKeyPressed(KEY_KP_1 + digit - 1)) {
      return digit;
    }
  }
  return 0;
}

/// Returns the digit button (1-9) clicked in this frame, or 0 if none.
int clicked_digit_button() {
  if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    return 0;
  }
  for (int digit = 1; digit <= SudokuBoard::max_dim; digit++) {
    if (CheckCollisionPointRec(GetMousePosition(), gui_view::digit_button_rect(digit))) {
      return digit;
    }
  }
  return 0;
}

bool control_down() {
  return IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
}

}  // namespace

GuiGame::GuiGame(const std::string& puzzle_file, short max_checks)
    : m_puzzles(read_puzzles(puzzle_file)), m_max_checks(max_checks), m_checks_left(max_checks) {
  if (m_puzzles.empty()) {
    throw std::runtime_error("No puzzles found in " + puzzle_file);
  }
}

bool GuiGame::should_quit() const {
  return m_quit;
}

//=== Event handling

void GuiGame::process_events() {
  switch (m_screen) {
  case screen_e::MAIN_MENU:
    process_menu_events();
    break;
  case screen_e::PLAYING:
    process_game_events();
    break;
  case screen_e::VICTORY:
    process_victory_events();
    break;
  }
}

void GuiGame::process_menu_events() {
  std::size_t total = m_puzzles.size();

  if (clicked(button_e::MENU_PREVIOUS) || pressed_or_repeated(KEY_LEFT)) {
    m_current_puzzle = (m_current_puzzle + total - 1) % total;
  } else if (clicked(button_e::MENU_NEXT) || pressed_or_repeated(KEY_RIGHT)) {
    m_current_puzzle = (m_current_puzzle + 1) % total;
  } else if (clicked(button_e::MENU_PLAY) || IsKeyPressed(KEY_ENTER)) {
    start_match();
  } else if (clicked(button_e::MENU_QUIT)) {
    m_quit = true;
  }
}

void GuiGame::process_game_events() {
  int row = -1;
  int col = -1;
  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
      gui_view::cell_at(gui_view::game_board_area(), GetMousePosition(), row, col)) {
    select_cell(row, col);
  }

  if (pressed_or_repeated(KEY_UP)) {
    move_selection(-1, 0);
  } else if (pressed_or_repeated(KEY_DOWN)) {
    move_selection(1, 0);
  } else if (pressed_or_repeated(KEY_LEFT)) {
    move_selection(0, -1);
  } else if (pressed_or_repeated(KEY_RIGHT)) {
    move_selection(0, 1);
  }

  int digit = typed_digit();
  if (digit == 0) {
    digit = clicked_digit_button();
  }
  if (digit != 0) {
    place_digit(digit);
  }

  if (clicked(button_e::GAME_ERASE) || IsKeyPressed(KEY_DELETE) || IsKeyPressed(KEY_BACKSPACE)) {
    erase_digit();
  } else if (clicked(button_e::GAME_UNDO) || (control_down() && IsKeyPressed(KEY_Z))) {
    undo_move();
  } else if (clicked(button_e::GAME_CHECK)) {
    use_check();
  } else if (clicked(button_e::GAME_BACK)) {
    m_screen = screen_e::MAIN_MENU;
  }
}

void GuiGame::process_victory_events() {
  if (clicked(button_e::VICTORY_MENU) || IsKeyPressed(KEY_ENTER)) {
    m_screen = screen_e::MAIN_MENU;
  }
}

void GuiGame::update() {
  if (m_screen == screen_e::PLAYING && m_board.is_solved()) {
    m_screen = screen_e::VICTORY;
  }
}

void GuiGame::render() const {
  switch (m_screen) {
  case screen_e::MAIN_MENU:
    gui_view::draw_menu(m_puzzles[m_current_puzzle], m_current_puzzle, m_puzzles.size());
    break;
  case screen_e::PLAYING: {
    gui_view::BoardHighlight highlight;
    highlight.selected_row = m_selected_row;
    highlight.selected_col = m_selected_col;
    highlight.show_check = m_show_check;
    gui_view::draw_game(m_board, highlight, m_checks_left, m_msg);
    break;
  }
  case screen_e::VICTORY:
    gui_view::draw_victory(m_board);
    break;
  }
}

//=== Match actions

void GuiGame::start_match() {
  m_board = m_puzzles[m_current_puzzle];
  m_history.clear();
  m_checks_left = m_max_checks;
  m_show_check = false;
  m_selected_row = -1;
  m_selected_col = -1;
  m_msg = "Select a cell and type a digit.";
  m_screen = screen_e::PLAYING;
}

bool GuiGame::has_selection() const {
  return m_selected_row >= 0 && m_selected_col >= 0;
}

void GuiGame::select_cell(int row, int col) {
  m_selected_row = row;
  m_selected_col = col;
}

void GuiGame::move_selection(int row_step, int col_step) {
  if (!has_selection()) {
    select_cell(0, 0);
    return;
  }
  // Wraps around the board edges.
  int row = (m_selected_row + row_step + SudokuBoard::max_dim) % SudokuBoard::max_dim;
  int col = (m_selected_col + col_step + SudokuBoard::max_dim) % SudokuBoard::max_dim;
  select_cell(row, col);
}

void GuiGame::place_digit(int digit) {
  if (!has_selection()) {
    m_msg = "Select a cell first.";
    return;
  }
  if (m_board.is_const(m_selected_row, m_selected_col)) {
    m_msg = "This digit is part of the puzzle and can't be changed.";
    return;
  }

  auto previous_value = m_board.get(m_selected_row, m_selected_col);
  if (previous_value == digit) {
    return;
  }

  bool valid_play = m_board.is_valid_play(m_selected_row, m_selected_col, digit);
  m_board.place(m_selected_row, m_selected_col, digit);
  m_history.push_back({ m_selected_row, m_selected_col, previous_value });
  m_show_check = false;

  m_msg = valid_play ? "" : "Warning: this digit breaks the Sudoku rules.";
}

void GuiGame::erase_digit() {
  if (!has_selection()) {
    m_msg = "Select a cell first.";
    return;
  }

  auto previous_value = m_board.get(m_selected_row, m_selected_col);
  if (!m_board.remove(m_selected_row, m_selected_col)) {
    m_msg = m_board.is_const(m_selected_row, m_selected_col) ? "This digit is part of the puzzle and can't be erased."
                                                             : "There is no digit to erase here.";
    return;
  }

  m_history.push_back({ m_selected_row, m_selected_col, previous_value });
  m_show_check = false;
  m_msg.clear();
}

void GuiGame::undo_move() {
  if (m_history.empty()) {
    m_msg = "There is nothing to undo.";
    return;
  }

  Move last_move = m_history.back();
  m_history.pop_back();
  m_board.undo(last_move.row, last_move.col, last_move.previous_value);
  select_cell(last_move.row, last_move.col);
  m_show_check = false;
  m_msg = "Last move undone.";
}

void GuiGame::use_check() {
  if (m_checks_left <= 0) {
    m_msg = "You have no checks left.";
    return;
  }
  m_checks_left--;
  m_show_check = true;
  m_msg = "Green digits are correct, red digits are wrong.";
}
