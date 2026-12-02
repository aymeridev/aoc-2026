#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include "../io_utils.hpp"


int main() {
    std::vector ids = read_lines<int>(INPUT_FILE);

    auto unique_ids = std::vector(ids);


    std::ranges::sort(unique_ids);
    auto tail = std::ranges::unique(unique_ids);
    unique_ids.erase(tail.begin(), tail.end());

    std::unordered_map<int, int> ids_map {};
    for (const int id : ids) {
        ids_map[id]++;
    }
    int value = 0;
    for (int i = 0; i < 3; ++i) {
        int current_max_index = 0;
        for (int j = 1; j < unique_ids.size(); ++j) {
            if (ids_map[unique_ids[j]] > ids_map[unique_ids[current_max_index]]) {
                current_max_index = j;
            }
        }
        if (value == 0) value = unique_ids[current_max_index];
        else value *= unique_ids[current_max_index];
        unique_ids.erase(unique_ids.begin() + current_max_index);
    }
    std::cout << value << '\n';


    return EXIT_SUCCESS;
}