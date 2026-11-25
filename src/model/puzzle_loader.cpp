/**
 * @file puzzle_loader.cpp
 * @brief Implementation of the puzzle loader.
 */

#include "puzzle_loader.hpp"

#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <cstdint>
#include <array>
#include <string>
#include <limits>
#include <filesystem>

namespace {

/**
 * @brief Reads every puzzle stored in a binary .skp file.
 *
 * @param file_path Path of the .skp file.
 * @return The puzzles read, in file order.
 * @throw std::runtime_error If the file can't be opened or its content is invalid.
 */
std::vector<SudokuBoard> read_skp(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("Couldn't open " + file_path);
    }

    // Cabeçalho
    char magic[3];
    std::uint8_t version;
    std::uint32_t puzzle_count;

    file.read(magic, sizeof(magic));
    file.read(reinterpret_cast<char*>(&version), sizeof(version));
    file.read(reinterpret_cast<char*>(&puzzle_count), sizeof(puzzle_count));

    if (!file || magic[0] != 'S' || magic[1] != 'K' || magic[2] != 'P') {
        throw std::runtime_error("Invalid SKP file.");
    }

    if (version != 1) {
        throw std::runtime_error("Unsupported SKP version.");
    }

    if (puzzle_count == 0) {
        throw std::runtime_error("No puzzles found.");
    }

    constexpr std::size_t puzzle_size =
        SudokuBoard::max_dim * SudokuBoard::max_dim;

    std::vector<SudokuBoard> puzzles;
    puzzles.reserve(puzzle_count);

    for (std::uint32_t i = 0; i < puzzle_count; ++i) {
        SudokuBoard board;
        std::array<std::int8_t, puzzle_size> values{};

        file.read(reinterpret_cast<char*>(values.data()), values.size());

        if (!file) {
            throw std::runtime_error("Incomplete SKP file.");
        }

        for (std::size_t j = 0; j < puzzle_size; ++j) {
            if (values[j] == 0 || values[j] < -9 || values[j] > 9) {
                throw std::runtime_error("Invalid puzzle value.");
            }

            board.set(static_cast<int>(j), values[j]);
        }

        puzzles.push_back(board);
    }

    if (file.peek() != std::ifstream::traits_type::eof()) {
        throw std::runtime_error("Unexpected data at the end of SKP file.");
    }

    return puzzles;
}

}

std::vector<SudokuBoard> read_puzzles(const std::string& file_path) {
    std::filesystem::path path(file_path);

    if (path.extension() == ".skp") {
        return read_skp(file_path);
    }

    if (path.extension() != ".txt") {
        throw std::runtime_error("Unsupported puzzle file format.");
    }

    std::ifstream file(file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Couldn't open " + file_path);
    }

    std::vector<SudokuBoard> puzzles;
    SudokuBoard::value_type value;

    while (file >> value) {
        SudokuBoard current_board;

        for (int i = 0; i < SudokuBoard::max_dim * SudokuBoard::max_dim; i++) {
            if (i > 0 && !(file >> value)) {
                throw std::runtime_error("Incomplete puzzle.");
            }

            if (std::abs(value) == 0 || std::abs(value) > 9) {
                throw std::runtime_error("Invalid value.");
            }

            current_board.set(i, value);
        }

        puzzles.push_back(current_board);
    }

    if (puzzles.empty()) {
        throw std::runtime_error("No puzzles found...");
    }

    return puzzles;
}
