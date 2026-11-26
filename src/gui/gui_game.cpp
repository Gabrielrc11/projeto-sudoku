/**
 * @file gui_game.cpp
 * @brief Implementation of the game manager of the graphical version.
 */

#include "gui_game.hpp"

#include <algorithm>
#include <filesystem>
#include <stdexcept>

#include "raylib.h"
#include "gui_view.hpp"
#include "model/puzzle_loader.hpp"

using gui_view::button_e;

namespace {

constexpr std::size_t max_file_name_length = 100;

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

bool confirm_key_pressed() {
  return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
}

/// Adds the characters typed in this frame to @p text; BACKSPACE removes the last one.
void edit_text(std::string& text) {
  int character = GetCharPressed();
  while (character > 0) {
    bool printable = character >= 32 && character <= 126;
    if (printable && text.size() < max_file_name_length) {
      text.push_back(static_cast<char>(character));
    }
    character = GetCharPressed();
  }

  if (pressed_or_repeated(KEY_BACKSPACE) && !text.empty()) {
    text.pop_back();
  }
}

/// Returns the names of the .skm files of the current folder, in alphabetical order.
std::vector<std::string> list_match_files() {
  std::vector<std::string> files;
  std::error_code error;

  for (const auto& entry : std::filesystem::directory_iterator(".", error)) {
    if (entry.is_regular_file() && entry.path().extension() == ".skm") {
      files.push_back(entry.path().filename().string());
    }
  }

  std::sort(files.begin(), files.end());
  return files;
}

bool same_match(const MatchData& lhs, const MatchData& rhs) {
  return lhs.board == rhs.board && lhs.history == rhs.history && lhs.checks_left == rhs.checks_left &&
         lhs.max_checks == rhs.max_checks;
}

}  // namespace

GuiGame::GuiGame(const std::string& puzzle_file, short max_checks)
    : m_puzzles(read_puzzles(puzzle_file)), m_max_checks(max_checks) {
  if (m_puzzles.empty()) {
    throw std::runtime_error("No puzzles found in " + puzzle_file);
  }
}

bool GuiGame::should_quit() const {
  return m_quit;
}

bool GuiGame::has_selection() const {
  return m_selected_row >= 0 && m_selected_col >= 0;
}

bool GuiGame::has_unsaved_changes() const {
  return !same_match(m_match, m_saved_match);
}

bool GuiGame::is_in_match() const {
  return m_screen == screen_e::PLAYING || m_screen == screen_e::SAVING ||
         m_screen == screen_e::CONFIRMING_OVERWRITE || m_screen == screen_e::CONFIRMING_DISCARD;
}

//=== Event handling

void GuiGame::process_events() {
  if (WindowShouldClose()) {
    request_quit();
    return;
  }

  switch (m_screen) {
  case screen_e::MAIN_MENU:
    process_menu_events();
    break;
  case screen_e::LOADING:
    process_loading_events();
    break;
  case screen_e::PLAYING:
    process_game_events();
    break;
  case screen_e::SAVING:
    process_saving_events();
    break;
  case screen_e::CONFIRMING_OVERWRITE:
    process_overwrite_events();
    break;
  case screen_e::CONFIRMING_DISCARD:
    process_discard_events();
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
  } else if (clicked(button_e::MENU_PLAY) || confirm_key_pressed()) {
    start_match();
  } else if (clicked(button_e::MENU_LOAD)) {
    open_load_screen();
  } else if (clicked(button_e::MENU_QUIT)) {
    request_quit();
  }
}

void GuiGame::process_loading_events() {
  edit_text(m_typed_text);

  // Mouse wheel scrolls the file list.
  float wheel = GetMouseWheelMove();
  if (wheel < 0 && m_first_visible_file + gui_view::load_list_visible_rows < m_match_files.size()) {
    m_first_visible_file++;
  } else if (wheel > 0 && m_first_visible_file > 0) {
    m_first_visible_file--;
  }

  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    for (std::size_t row = 0; row < gui_view::load_list_visible_rows; row++) {
      std::size_t file_index = m_first_visible_file + row;
      if (file_index < m_match_files.size() &&
          CheckCollisionPointRec(GetMousePosition(), gui_view::load_file_rect(row))) {
        if (!load_match(m_match_files[file_index])) {
          m_dialog_msg = "Couldn't load the match from '" + m_match_files[file_index] + "'.";
        }
        return;
      }
    }
  }

  if (clicked(button_e::LOAD_CONFIRM) || confirm_key_pressed()) {
    if (m_typed_text.empty()) {
      m_dialog_msg = "Click a saved match or type a file path.";
    } else if (!load_match(m_typed_text)) {
      m_dialog_msg = "Couldn't load the match from '" + m_typed_text + "'.";
    }
  } else if (clicked(button_e::LOAD_CANCEL) || IsKeyPressed(KEY_ESCAPE)) {
    m_screen = screen_e::MAIN_MENU;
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
  } else if (clicked(button_e::GAME_SAVE) || (control_down() && IsKeyPressed(KEY_S))) {
    open_save_dialog();
  } else if (clicked(button_e::GAME_BACK)) {
    leave_match();
  }
}

void GuiGame::process_saving_events() {
  edit_text(m_typed_text);

  if (clicked(button_e::DIALOG_CONFIRM) || confirm_key_pressed()) {
    confirm_save();
  } else if (clicked(button_e::DIALOG_CANCEL) || IsKeyPressed(KEY_ESCAPE)) {
    m_screen = screen_e::PLAYING;
  }
}

void GuiGame::process_overwrite_events() {
  if (clicked(button_e::DIALOG_CONFIRM) || IsKeyPressed(KEY_Y) || confirm_key_pressed()) {
    save_to(m_typed_text);
  } else if (clicked(button_e::DIALOG_CANCEL) || IsKeyPressed(KEY_N) || IsKeyPressed(KEY_ESCAPE)) {
    m_screen = screen_e::SAVING;
  }
}

void GuiGame::process_discard_events() {
  if (clicked(button_e::DIALOG_CONFIRM) || IsKeyPressed(KEY_Y) || confirm_key_pressed()) {
    if (m_after_discard == after_discard_e::QUIT) {
      m_quit = true;
    } else {
      m_screen = screen_e::MAIN_MENU;
    }
  } else if (clicked(button_e::DIALOG_CANCEL) || IsKeyPressed(KEY_N) || IsKeyPressed(KEY_ESCAPE)) {
    m_screen = screen_e::PLAYING;
  }
}

void GuiGame::process_victory_events() {
  if (clicked(button_e::VICTORY_MENU) || confirm_key_pressed()) {
    m_screen = screen_e::MAIN_MENU;
  }
}

void GuiGame::update() {
  if (m_screen == screen_e::PLAYING && m_match.board.is_solved()) {
    m_screen = screen_e::VICTORY;
  }
}

//=== Drawing

void GuiGame::draw_current_match() const {
  gui_view::BoardHighlight highlight;
  highlight.selected_row = m_selected_row;
  highlight.selected_col = m_selected_col;
  highlight.show_check = m_show_check;

  gui_view::MatchInfo info;
  info.checks_left = m_match.checks_left;
  info.save_file = m_save_file;
  info.has_unsaved_changes = has_unsaved_changes();

  gui_view::draw_game(m_match.board, highlight, info, m_msg);
}

void GuiGame::render() const {
  switch (m_screen) {
  case screen_e::MAIN_MENU:
    gui_view::draw_menu(m_puzzles[m_current_puzzle], m_current_puzzle, m_puzzles.size());
    break;
  case screen_e::LOADING:
    gui_view::draw_load_screen(m_match_files, m_first_visible_file, m_typed_text, m_dialog_msg);
    break;
  case screen_e::PLAYING:
    draw_current_match();
    break;
  case screen_e::SAVING:
    draw_current_match();
    gui_view::draw_save_dialog(m_typed_text, m_dialog_msg);
    break;
  case screen_e::CONFIRMING_OVERWRITE:
    draw_current_match();
    gui_view::draw_confirm_dialog("Overwrite file?", "'" + m_typed_text + "' already exists.");
    break;
  case screen_e::CONFIRMING_DISCARD:
    draw_current_match();
    gui_view::draw_confirm_dialog("Discard changes?", "This match has unsaved changes.");
    break;
  case screen_e::VICTORY:
    gui_view::draw_victory(m_match.board);
    break;
  }
}

//=== Match actions

void GuiGame::start_match() {
  m_match = MatchData{};
  m_match.board = m_puzzles[m_current_puzzle];
  m_match.max_checks = m_max_checks;
  m_match.checks_left = m_max_checks;
  m_saved_match = m_match;
  m_save_file.clear();

  m_show_check = false;
  m_selected_row = -1;
  m_selected_col = -1;
  m_msg = "Select a cell and type a digit.";
  m_screen = screen_e::PLAYING;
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
  if (m_match.board.is_const(m_selected_row, m_selected_col)) {
    m_msg = "This digit is part of the puzzle and can't be changed.";
    return;
  }

  auto previous_value = m_match.board.get(m_selected_row, m_selected_col);
  if (previous_value == digit) {
    return;
  }

  bool valid_play = m_match.board.is_valid_play(m_selected_row, m_selected_col, digit);
  m_match.board.place(m_selected_row, m_selected_col, digit);
  m_match.history.push_back({ command_e::PLACE, m_selected_row, m_selected_col, previous_value });
  m_show_check = false;

  m_msg = valid_play ? "" : "Warning: this digit breaks the Sudoku rules.";
}

void GuiGame::erase_digit() {
  if (!has_selection()) {
    m_msg = "Select a cell first.";
    return;
  }

  auto previous_value = m_match.board.get(m_selected_row, m_selected_col);
  if (!m_match.board.remove(m_selected_row, m_selected_col)) {
    m_msg = m_match.board.is_const(m_selected_row, m_selected_col)
                ? "This digit is part of the puzzle and can't be erased."
                : "There is no digit to erase here.";
    return;
  }

  m_match.history.push_back({ command_e::REMOVE, m_selected_row, m_selected_col, previous_value });
  m_show_check = false;
  m_msg.clear();
}

void GuiGame::undo_move() {
  if (m_match.history.empty()) {
    m_msg = "There is nothing to undo.";
    return;
  }

  MatchMove last_move = m_match.history.back();
  m_match.history.pop_back();
  m_match.board.undo(last_move.row, last_move.col, last_move.previous_value);
  select_cell(last_move.row, last_move.col);
  m_show_check = false;
  m_msg = "Last move undone.";
}

void GuiGame::use_check() {
  if (m_match.checks_left <= 0) {
    m_msg = "You have no checks left.";
    return;
  }
  m_match.checks_left--;
  m_show_check = true;
  m_msg = "Green digits are correct, red digits are wrong.";
}

//=== Saving, loading and leaving

void GuiGame::open_save_dialog() {
  m_typed_text = m_save_file.empty() ? next_untitled_match_name() : m_save_file;
  m_dialog_msg.clear();
  m_screen = screen_e::SAVING;
}

void GuiGame::confirm_save() {
  if (m_typed_text.empty()) {
    m_dialog_msg = "Type a file name.";
    return;
  }

  // Matches always use the .skm extension (the terminal version requires it).
  if (std::filesystem::path(m_typed_text).extension() != ".skm") {
    m_typed_text += ".skm";
  }

  bool is_current_file = m_typed_text == m_save_file;
  if (!is_current_file && std::filesystem::exists(m_typed_text)) {
    m_screen = screen_e::CONFIRMING_OVERWRITE;
    return;
  }

  save_to(m_typed_text);
}

void GuiGame::save_to(const std::string& path) {
  if (!write_match_file(path, m_match)) {
    m_dialog_msg = "Couldn't save the match to '" + path + "'.";
    m_screen = screen_e::SAVING;
    return;
  }

  m_saved_match = m_match;
  m_save_file = path;
  m_msg = "Match saved to '" + path + "'.";
  m_screen = screen_e::PLAYING;
}

void GuiGame::open_load_screen() {
  m_match_files = list_match_files();
  m_first_visible_file = 0;
  m_typed_text.clear();
  m_dialog_msg.clear();
  m_screen = screen_e::LOADING;
}

bool GuiGame::load_match(const std::string& path) {
  MatchData loaded;
  if (!read_match_file(path, loaded)) {
    return false;
  }

  m_match = loaded;
  m_saved_match = loaded;
  m_save_file = path;

  m_show_check = false;
  m_selected_row = -1;
  m_selected_col = -1;
  m_msg = "Match loaded from '" + path + "'.";
  m_screen = screen_e::PLAYING;
  return true;
}

void GuiGame::leave_match() {
  if (has_unsaved_changes()) {
    m_after_discard = after_discard_e::GO_TO_MENU;
    m_screen = screen_e::CONFIRMING_DISCARD;
  } else {
    m_screen = screen_e::MAIN_MENU;
  }
}

void GuiGame::request_quit() {
  bool already_asking = m_screen == screen_e::CONFIRMING_DISCARD && m_after_discard == after_discard_e::QUIT;

  if (is_in_match() && has_unsaved_changes() && !already_asking) {
    m_after_discard = after_discard_e::QUIT;
    m_screen = screen_e::CONFIRMING_DISCARD;
  } else {
    m_quit = true;
  }
}
