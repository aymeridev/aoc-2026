#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include "io_utils.hpp"

namespace {
    int run(const bool most_common, const std::vector<int> &ids) {
        auto unique_ids = std::vector(ids);

        std::ranges::sort(unique_ids);
        auto tail = std::ranges::unique(unique_ids);
        unique_ids.erase(tail.begin(), tail.end());

        if (unique_ids.size() < 3) throw std::invalid_argument("not enough unique ids!");

        std::unordered_map<int, int> ids_map {};
        for (const int id : ids) ids_map[id]++;
        int value = 1; // one by default to be multiplied
        for (int i = 0; i < 3; ++i) {
            std::size_t current_max_index = 0;
            for (std::size_t j = 1; j < unique_ids.size(); ++j) {
                const int max_value = ids_map[unique_ids[current_max_index]];
                // ReSharper disable once CppTooWideScopeInitStatement
                const int j_value = ids_map[unique_ids[j]];
                if ((most_common && j_value > max_value)
                    || (!most_common && j_value < max_value)) {
                    current_max_index = j;
                }
            }
            value *= unique_ids[current_max_index];
            unique_ids.erase(unique_ids.begin() + static_cast<int>(current_max_index));
        }
        return value;
    }
}

int main() {
    const std::vector ids = read_int(INPUT_FILE);
    std::cout << "part 1: " << run(true, ids) << '\n';
    std::cout << "part 2: " << run(false, ids) << '\n';

    return EXIT_SUCCESS;
}