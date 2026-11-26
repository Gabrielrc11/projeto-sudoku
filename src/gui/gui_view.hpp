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
#include <vector>

#include "raylib.h"
#include "model/sudoku_board.hpp"

namespace gui_view {

constexpr int window_width = 960;
constexpr int window_height = 680;

/// How many saved matches the load screen lists at the same time.
constexpr std::size_t load_list_visible_rows = 8;

/// Every clickable button of the interface, except the digit buttons and the file list.
enum class button_e : std::uint8_t {
  MENU_PREVIOUS,
  MENU_NEXT,
  MENU_PLAY,
  MENU_LOAD,
  MENU_QUIT,
  GAME_ERASE,
  GAME_CHECK,
  GAME_UNDO,
  GAME_SAVE,
  GAME_BACK,
  VICTORY_MENU,
  DIALOG_CONFIRM,  //!< "Save" / "Yes" button of the dialogs.
  DIALOG_CANCEL,   //!< "Cancel" / "No" button of the dialogs.
  LOAD_CONFIRM,
  LOAD_CANCEL,
};

/// What should be highlighted when a board is drawn.
struct BoardHighlight {
  int selected_row = -1;    //!< Selected cell row (-1 = no selection).
  int selected_col = -1;    //!< Selected cell column (-1 = no selection).
  bool show_check = false;  //!< Paint player digits green (correct) or red (wrong).
};

/// Information shown in the side panel of the match screen.
struct MatchInfo {
  short checks_left = 0;
  std::string save_file;         //!< Empty if the match was never saved.
  bool has_unsaved_changes = false;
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

/// Position of the row @p visible_index (0 to load_list_visible_rows - 1) of the load screen list.
Rectangle load_file_rect(std::size_t visible_index);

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
               const MatchInfo& info,
               const std::string& msg);

/// Draws the victory message on top of the solved board.
void draw_victory(const SudokuBoard& board);

/// Draws the "save match" dialog on top of the current screen.
void draw_save_dialog(const std::string& file_name, const std::string& msg);

/// Draws a yes/no question on top of the current screen.
void draw_confirm_dialog(const std::string& title, const std::string& detail);

/**
 * @brief Draws the load screen.
 * @param files Saved matches found in the current folder.
 * @param first_visible Index of the first file shown in the list (scroll position).
 * @param typed_path Text typed in the path field.
 * @param msg Error message (may be empty).
 */
void draw_load_screen(const std::vector<std::string>& files,
                      std::size_t first_visible,
                      const std::string& typed_path,
                      const std::string& msg);

}  // namespace gui_view

#endif
