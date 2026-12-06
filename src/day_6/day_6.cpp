#include <print>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

#include "io_utils.hpp"

int main() {
    std::unordered_map<int, int> lights;
    std::unordered_set<int> disabled_lights;
    const auto input = read_lines(INPUT_FILE);
    while (lights.size() != 1) {
        lights.clear();
        for (const auto& line: input) {
            std::stringstream ss(line);
            std::string chunk;

            std::getline(ss, chunk, '-');
            int base_light = std::stoi(chunk);

            if (disabled_lights.contains(base_light)) continue;

            while (std::getline(ss, chunk, ',')) {
                int connected_light = std::stoi(chunk);
                if (disabled_lights.contains(connected_light)) continue;
                lights[base_light]++;
                lights[connected_light]++;
            }
        }
        std::erase_if(lights, [&disabled_lights](const auto& pair) {
            if (pair.second != 4) {
                disabled_lights.insert(pair.first);
                return true;
            }
            return false;
        });
    }
    std::println("part 1: {}", lights.begin()->first);
    return 0;
}
