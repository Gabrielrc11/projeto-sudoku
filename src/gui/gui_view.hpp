#ifndef GUI_VIEW_HPP
#define GUI_VIEW_HPP

/**
 * @file gui_view.hpp
 * @brief Layout and drawing functions of the graphical (raylib) interface.
 *
 * The layout functions are shared by the drawing code and by the event
 * handling code, so a button is always clicked exactly where it is drawn.
 */

#include <cstdint>
#include <string>

#include "raylib.h"
#include "model/sudoku_board.hpp"

namespace gui_view {

constexpr int window_width = 960;
constexpr int window_height = 680;

/// Every clickable button of the interface, except the digit buttons.
enum class button_e : std::uint8_t {
  MENU_PREVIOUS,
  MENU_NEXT,
  MENU_PLAY,
  MENU_QUIT,
  GAME_ERASE,
  GAME_CHECK,
  GAME_UNDO,
  GAME_BACK,
  VICTORY_MENU,
};

/// What should be highlighted when a board is drawn.
struct BoardHighlight {
  int selected_row = -1;    //!< Selected cell row (-1 = no selection).
  int selected_col = -1;    //!< Selected cell column (-1 = no selection).
  bool show_check = false;  //!< Paint player digits green (correct) or red (wrong).
};

//=== Layout

/// Area (square) where the board is drawn during a match.
Rectangle game_board_area();

/// Area (square) where the puzzle preview is drawn in the main menu.
Rectangle menu_preview_area();

/// Position of a button on the screen.
Rectangle button_rect(button_e button);

/// Position of the button that places @p digit (1 to 9).
Rectangle digit_button_rect(int digit);

/**
 * @brief Finds which cell of the board drawn in @p area contains @p point.
 * @return true if the point is inside the board; row and col are filled in.
 */
bool cell_at(Rectangle area, Vector2 point, int& row, int& col);

//=== Drawing

/// Draws a 9x9 board inside @p area.
void draw_board(const SudokuBoard& board, Rectangle area, const BoardHighlight& highlight = {});

/// Draws the main menu, with a preview of the puzzle @p index (0-based) of @p total.
void draw_menu(const SudokuBoard& preview, std::size_t index, std::size_t total);

/// Draws the match screen: board, digit pad, action buttons and messages.
void draw_game(const SudokuBoard& board,
               const BoardHighlight& highlight,
               short checks_left,
               const std::string& msg);

/// Draws the victory message on top of the solved board.
void draw_victory(const SudokuBoard& board);

}  // namespace gui_view

#endif
