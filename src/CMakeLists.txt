#=== Main App ===
add_executable( ${APP_NAME}
  main.cpp
  model/sudoku_board.cpp
  model/puzzle_loader.cpp
  model/match_io.cpp
  view/sudoku_view.cpp
  controller/sudoku_gm.cpp
  controller/module_cli.cpp
  controller/command_parser.cpp
)
target_compile_features( ${APP_NAME}  PUBLIC cxx_std_17 )
# target_compile_options( ${LIB_NAME} PRIVATE -Wall -pedantic -O3)
target_compile_options( ${APP_NAME} PRIVATE -Wall -pedantic -g)
target_include_directories( ${APP_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/lib ${CMAKE_SOURCE_DIR}/src )

# Define where the binary will be output to.
set_target_properties(${APP_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

#=== Graphical version (raylib) ===
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)  # Don't build raylib examples.
FetchContent_Declare(
  raylib
  URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

set ( GUI_APP_NAME "sudoku_gui")
add_executable( ${GUI_APP_NAME}
  gui/gui_main.cpp
  gui/gui_game.cpp
  gui/gui_view.cpp
  model/sudoku_board.cpp
  model/puzzle_loader.cpp
  model/match_io.cpp
)
target_compile_features( ${GUI_APP_NAME} PUBLIC cxx_std_17 )
target_compile_options( ${GUI_APP_NAME} PRIVATE -Wall -pedantic -g)
target_include_directories( ${GUI_APP_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/lib ${CMAKE_SOURCE_DIR}/src )
target_link_libraries( ${GUI_APP_NAME} PRIVATE raylib )
set_target_properties(${GUI_APP_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
