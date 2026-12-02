#include <iostream>
#include "io_utils.hpp"


int main() {

    auto positive_mod = [](int a, int b) {
        int r = a % b;
        return (r < 0) ? r + b : r;
    };

    const std::unordered_map<char, std::size_t> char_values = {
        { 'r', 1 },
        { 'o', 2 },
        { 'y', 3 },
        { 'g', 4 },
        { 'b', 5 },
        { 'v', 6 },
    };

    int current = 1; // start at 'r'
    int position = 0;
    for (const auto c : read_file(INPUT_FILE)) {
        int delta = positive_mod(char_values.at(c) - current - 1, 6) + 1;
        current = positive_mod(current + delta, 6);
        position += delta;
    }
    std::cout << position << '\n';
    return EXIT_SUCCESS;
}