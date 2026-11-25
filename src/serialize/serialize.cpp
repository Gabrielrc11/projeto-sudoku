
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

constexpr std::size_t PUZZLE_SIZE = 81;

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: ./serialize_puzzles input.txt output.skp\n";
        return 1;
    }

    const std::string input_path = argv[1];
    const std::string output_path = argv[2];

    std::ifstream input(input_path);

    if (!input.is_open()) {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    std::vector<std::int8_t> values;
    int value;

    while (input >> value) {
        if (value == 0 || value < -9 || value > 9) {
            std::cerr << "Invalid puzzle value: " << value << '\n';
            return 1;
        }

        values.push_back(static_cast<std::int8_t>(value));
    }

    if (!input.eof()) {
        std::cerr << "Invalid data in input file.\n";
        return 1;
    }

    if (values.empty()) {
        std::cerr << "No puzzles found.\n";
        return 1;
    }

    if (values.size() % PUZZLE_SIZE != 0) {
        std::cerr << "Incomplete puzzle: expected 81 values per puzzle.\n";
        return 1;
    }

    const std::uint32_t puzzle_count =
        static_cast<std::uint32_t>(values.size() / PUZZLE_SIZE);

    std::ofstream output(output_path, std::ios::binary);

    if (!output.is_open()) {
        std::cerr << "Couldn't open output file.\n";
        return 1;
    }

    const char magic[3] = {'S', 'K', 'P'};
    const std::uint8_t version = 1;

    output.write(magic, sizeof(magic));
    output.write(reinterpret_cast<const char*>(&version), sizeof(version));

    for (int i = 0; i < 4; ++i) {
        std::uint8_t byte = (puzzle_count >> (i * 8)) & 0xFF;
        output.write(reinterpret_cast<const char*>(&byte), sizeof(byte));
    }

    output.write(
        reinterpret_cast<const char*>(values.data()),
        static_cast<std::streamsize>(values.size())
    );

    if (!output) {
        std::cerr << "Failed to write output file.\n";
        return 1;
    }

    std::cout << "Successfully serialized "
              << puzzle_count << " puzzle(s).\n";

    std::cout << "Output: " << output_path << '\n';

    return 0;
}
