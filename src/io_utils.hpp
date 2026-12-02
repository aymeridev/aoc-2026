#pragma once
#include <vector>
#include <fstream>
#include <string>
#include <filesystem>
#include <charconv>
#include <stdexcept>

template <typename T>
[[nodiscard]] std::vector<T> read_lines(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("cannot open " + path.string());

    std::string line;
    std::vector<T> values;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if constexpr (std::is_same_v<T, std::string>) {
            values.push_back(line);
        } else {
            T value {};
            const char* end = line.data() + line.size();
            auto [ptr, ec] = std::from_chars(line.data(), end, value);
            if (ec != std::errc() || ptr != end) throw std::invalid_argument(line);
            values.push_back(value);
        }
    }
    return values;
}