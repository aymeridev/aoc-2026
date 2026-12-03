#include <iostream>
#include "io_utils.hpp"

namespace {
    constexpr auto positive_mod = [](const int a, const int b) {
        const int r = a % b;
        return (r < 0) ? r + b : r;
    };


    int part_1(const std::string& input) {
        const std::string_view char_values = "roygbv";

        int current = 1; // start at 'r'
        int position = 0;
        for (const auto c : input) {
            const int delta = positive_mod(char_values.find(c) - current - 1, 6) + 1;
            current = positive_mod(current + delta, 6);
            position += delta;
        }
        return position;
    }

    int part_2(const std::string& input) {
        std::unordered_map<char, std::size_t> char_count = {};

        for (const auto c : input) char_count[c]++;

        int current = 1; // start at 'r'
        int position = 0;
        const std::string_view char_values = "roygbv";

        for (std::size_t i = 0; i < input.size(); ++i) {
            int best_delta = 0;
            char best_c = 'r';
            for (const auto c : char_values) {
                if (char_count.contains(c) && char_count.at(c) > 0) {
                    int delta = positive_mod(char_values.find(c) - current - 1, 6) + 1;
                    if (delta >= best_delta) {
                        best_delta = delta;
                        best_c = c;
                    }
                }
            }
            char_count.at(best_c)--;
            current = positive_mod(current + best_delta, 6);
            position += best_delta;
        }
        return position;
    }
}

int main() {
    const auto input = read_file(INPUT_FILE);
    std::cout << "part 1: " << part_1(input) << '\n';
    std::cout << "part 2: " << part_2(input) << '\n';
    return EXIT_SUCCESS;
}