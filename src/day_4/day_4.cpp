#include <iostream>
#include <print>
#include <string>
#include <ranges>
#include "io_utils.hpp"
#include <vector>


namespace {
    int get_pattern_length(const std::string& code) {
        for (int pat_l = 1; pat_l < static_cast<int>(code.size()); ++pat_l) {
            std::string pattern = code.substr(0, pat_l);
            bool all_match = true;
            for (std::size_t i = 0; i < code.size(); ++i) {
                if (code[i] == pattern[i % pat_l]) continue;
                if (pattern[i % pat_l] == '?') {
                    pattern[i % pat_l] = code[i];
                }
                else if (code[i] != '?') all_match = false;
            }
            if (all_match) return pat_l;
        }
        return code.size();
    }
}


int main() {
    int sum = 0;
    const auto input = read_lines(INPUT_FILE);
    for (const auto& line: input) {
        sum += get_pattern_length(line);
    }
    std::println("part1 : {}", sum);
    std::println("part1 : {}",  get_pattern_length(input | std::ranges::views::join
        | std::ranges::to<std::string>()));
}