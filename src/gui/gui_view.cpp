/**
 * @file gui_view.cpp
 * @brief Implementation of the layout and drawing functions of the graphical interface.
 */

#include "gui_view.hpp"

#include <algorithm>
#include <vector>

namespace {

//=== Colors

const Color background_color{ 245, 240, 230, 255 };
const Color cell_color{ 255, 255, 255, 255 };
const Color peer_color{ 226, 235, 248, 255 };          // Same row, column or block of the selection.
const Color same_digit_color{ 200, 218, 245, 255 };    // Same digit as the selected cell.
const Color selected_color{ 160, 195, 240, 255 };
const Color correct_color{ 200, 240, 200, 255 };
const Color wrong_color{ 250, 200, 200, 255 };
const Color thin_line_color{ 190, 190, 190, 255 };
const Color thick_line_color{ 40, 40, 40, 255 };
const Color given_digit_color{ 30, 30, 30, 255 };
const Color player_digit_color{ 30, 90, 200, 255 };
const Color conflict_digit_color{ 210, 40, 40, 255 };
const Color button_color{ 70, 110, 170, 255 };
const Color button_hover_color{ 95, 140, 205, 255 };
const Color button_disabled_color{ 180, 180, 180, 255 };
const Color title_color{ 40, 40, 60, 255 };
const Color message_color{ 90, 60, 60, 255 };

//=== Helpers

/// Draws @p text horizontally centered on @p center_x.
void draw_text_centered(const std::string& text, int center_x, int y, int font_size, Color color) {
  int text_width = MeasureText(text.c_str(), font_size);
  DrawText(text.c_str(), center_x - text_width / 2, y, font_size, color);
}

/// Draws @p text centered inside @p rect.
void draw_text_in_rect(const std::string& text, Rectangle rect, int font_size, Color color) {
  int text_width = MeasureText(text.c_str(), font_size);
  int x = static_cast<int>(rect.x + (rect.width - text_width) / 2);
  int y = static_cast<int>(rect.y + (rect.height - font_size) / 2);
  DrawText(text.c_str(), x, y, font_size, color);
}

/// Draws a button; it lights up while the mouse is over it (if enabled).
void draw_button(Rectangle rect, const std::string& label, bool enabled = true, int font_size = 24) {
  bool hovered = enabled && CheckCollisionPointRec(GetMousePosition(), rect);
  Color color = !enabled ? button_disabled_color : (hovered ? button_hover_color : button_color);

  DrawRectangleRounded(rect, 0.25F, 8, color);
  draw_text_in_rect(label, rect, font_size, WHITE);
}

bool is_filled(const SudokuBoard& board, int row, int col) {
  return board.get(row, col) > 0;
}

bool has_selection(const gui_view::BoardHighlight& highlight) {
  return highlight.selected_row >= 0 && highlight.selected_col >= 0;
}

/// True if (row, col) shares a row, a column or a 3x3 block with the selected cell.
bool is_peer_of_selection(const gui_view::BoardHighlight& highlight, int row, int col) {
  if (!has_selection(highlight)) {
    return false;
  }
  bool same_row = row == highlight.selected_row;
  bool same_col = col == highlight.selected_col;
  bool same_block = (row / 3 == highlight.selected_row / 3) && (col / 3 == highlight.selected_col / 3);
  return same_row || same_col || same_block;
}

Color cell_background(const SudokuBoard& board, const gui_view::BoardHighlight& highlight, int row, int col) {
  bool is_player_digit = is_filled(board, row, col) && !board.is_const(row, col);

  if (highlight.show_check && is_player_digit) {
    return board.is_correct(row, col) ? correct_color : wrong_color;
  }

  if (row == highlight.selected_row && col == highlight.selected_col) {
    return selected_color;
  }

  if (has_selection(highlight) && is_filled(board, row, col) &&
      is_filled(board, highlight.selected_row, highlight.selected_col) &&
      board.get(row, col) == board.get(highlight.selected_row, highlight.selected_col)) {
    return same_digit_color;
  }

  if (is_peer_of_selection(highlight, row, col)) {
    return peer_color;
  }

  return cell_color;
}

Color digit_color(const SudokuBoard& board, int row, int col) {
  if (board.is_const(row, col)) {
    return given_digit_color;
  }
  if (!board.is_valid_play(row, col, board.get(row, col))) {
    return conflict_digit_color;
  }
  return player_digit_color;
}

Rectangle cell_rect(Rectangle area, int row, int col) {
  float cell_size = area.width / SudokuBoard::max_dim;
  return Rectangle{ area.x + col * cell_size, area.y + row * cell_size, cell_size, cell_size };
}

void draw_grid_lines(Rectangle area) {
  float cell_size = area.width / SudokuBoard::max_dim;

  for (int i = 0; i <= SudokuBoard::max_dim; i++) {
    bool is_block_border = i % 3 == 0;
    float thickness = is_block_border ? 3.0F : 1.0F;
    Color color = is_block_border ? thick_line_color : thin_line_color;
    float offset = i * cell_size;

    DrawLineEx({ area.x + offset, area.y }, { area.x + offset, area.y + area.height }, thickness, color);
    DrawLineEx({ area.x, area.y + offset }, { area.x + area.width, area.y + offset }, thickness, color);
  }
}

}  // namespace

namespace gui_view {

//=== Layout

Rectangle game_board_area() {
  return Rectangle{ 40, 70, 540, 540 };
}

Rectangle menu_preview_area() {
  return Rectangle{ 300, 120, 360, 360 };
}

Rectangle button_rect(button_e button) {
  switch (button) {
  case button_e::MENU_PREVIOUS:
    return Rectangle{ 200, 265, 70, 70 };
  case button_e::MENU_NEXT:
    return Rectangle{ 690, 265, 70, 70 };
  case button_e::MENU_PLAY:
    return Rectangle{ 300, 570, 170, 60 };
  case button_e::MENU_QUIT:
    return Rectangle{ 490, 570, 170, 60 };
  case button_e::GAME_ERASE:
    return Rectangle{ 630, 350, 290, 50 };
  case button_e::GAME_CHECK:
    return Rectangle{ 630, 410, 290, 50 };
  case button_e::GAME_UNDO:
    return Rectangle{ 630, 470, 290, 50 };
  case button_e::GAME_BACK:
    return Rectangle{ 630, 560, 290, 50 };
  case button_e::VICTORY_MENU:
    return Rectangle{ 360, 400, 240, 60 };
  }
  return Rectangle{ 0, 0, 0, 0 };
}

Rectangle digit_button_rect(int digit) {
  constexpr float pad_x = 630;
  constexpr float pad_y = 130;
  constexpr float size = 90;
  constexpr float gap = 10;

  int index = digit - 1;
  int pad_row = index / 3;
  int pad_col = index % 3;
  return Rectangle{ pad_x + pad_col * (size + gap), pad_y + pad_row * (size * 0.7F + gap), size, size * 0.7F };
}

bool cell_at(Rectangle area, Vector2 point, int& row, int& col) {
  if (!CheckCollisionPointRec(point, area)) {
    return false;
  }
  float cell_size = area.width / SudokuBoard::max_dim;
  row = static_cast<int>((point.y - area.y) / cell_size);
  col = static_cast<int>((point.x - area.x) / cell_size);
  return row >= 0 && row < SudokuBoard::max_dim && col >= 0 && col < SudokuBoard::max_dim;
}

//=== Drawing

void draw_board(const SudokuBoard& board, Rectangle area, const BoardHighlight& highlight) {
  float cell_size = area.width / SudokuBoard::max_dim;
  int font_size = static_cast<int>(cell_size * 0.6F);

  for (int row = 0; row < SudokuBoard::max_dim; row++) {
    for (int col = 0; col < SudokuBoard::max_dim; col++) {
      Rectangle rect = cell_rect(area, row, col);
      DrawRectangleRec(rect, cell_background(board, highlight, row, col));

      if (is_filled(board, row, col)) {
        draw_text_in_rect(std::to_string(board.get(row, col)), rect, font_size, digit_color(board, row, col));
      }
    }
  }

  draw_grid_lines(area);
}

void draw_menu(const SudokuBoard& preview, std::size_t index, std::size_t total) {
  ClearBackground(background_color);

  draw_text_centered("SUDOKU", window_width / 2, 30, 56, title_color);
  draw_board(preview, menu_preview_area());

  draw_button(button_rect(button_e::MENU_PREVIOUS), "<", true, 40);
  draw_button(button_rect(button_e::MENU_NEXT), ">", true, 40);

  std::string label = "Puzzle " + std::to_string(index + 1) + " of " + std::to_string(total);
  draw_text_centered(label, window_width / 2, 500, 28, title_color);
  draw_text_centered("Use the arrows to choose and ENTER to play", window_width / 2, 535, 18, message_color);

  draw_button(button_rect(button_e::MENU_PLAY), "Play");
  draw_button(button_rect(button_e::MENU_QUIT), "Quit");
}

void draw_game(const SudokuBoard& board,
               const BoardHighlight& highlight,
               short checks_left,
               const std::string& msg) {
  ClearBackground(background_color);

  draw_text_centered("SUDOKU", static_cast<int>(game_board_area().x + game_board_area().width / 2), 15, 44, title_color);
  draw_board(board, game_board_area(), highlight);

  // Side panel.
  draw_text_centered("Checks left: " + std::to_string(checks_left), 775, 80, 26, title_color);

  std::vector<SudokuBoard::value_type> digits_left = board.digits_left();
  for (int digit = 1; digit <= SudokuBoard::max_dim; digit++) {
    bool is_left = std::find(digits_left.begin(), digits_left.end(), digit) != digits_left.end();
    draw_button(digit_button_rect(digit), std::to_string(digit), is_left, 32);
  }

  draw_button(button_rect(button_e::GAME_ERASE), "Erase");
  draw_button(button_rect(button_e::GAME_CHECK), "Check", checks_left > 0);
  draw_button(button_rect(button_e::GAME_UNDO), "Undo");
  draw_button(button_rect(button_e::GAME_BACK), "Back to menu");

  // Message bar below the board.
  draw_text_centered(msg, static_cast<int>(game_board_area().x + game_board_area().width / 2), 630, 20, message_color);
  DrawText("Arrows: move   1-9: place   Del: erase   Ctrl+Z: undo", 40, 655, 16, GRAY);
}

void draw_victory(const SudokuBoard& board) {
  ClearBackground(background_color);
  draw_board(board, game_board_area());

  DrawRectangle(0, 0, window_width, window_height, Fade(BLACK, 0.55F));
  draw_text_centered("Congratulations!", window_width / 2, 260, 56, WHITE);
  draw_text_centered("You solved the puzzle.", window_width / 2, 330, 28, WHITE);
  draw_button(button_rect(button_e::VICTORY_MENU), "Back to menu");
}

}  // namespace gui_view
