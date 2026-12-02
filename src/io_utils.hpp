#pragma once
#include <vector>
#include <fstream>
#include <string>
#include <string_view>
#include <charconv>
#include <stdexcept>

template <typename T>
[[nodiscard]] std::vector<T> read_lines(const std::string_view path) {
    std::ifstream file(path.data());
    std::string line;
    std::vector<T> values;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if constexpr (std::is_same_v<T, std::string>) {
        } else {
            T value {};
            auto [ptr, ec] = std::from_chars(line.data(), line.data() + line.size(), value);
            if (ec != std::errc()) throw std::invalid_argument(line);

            values.emplace_back(value);
        }
    }
    return values;
}