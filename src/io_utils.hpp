#pragma once
#include <vector>
#include <fstream>
#include <string>
#include <filesystem>
#include <charconv>
#include <stdexcept>
#include <ranges>
#include <sstream>

inline std::string read_file(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("cannot open " + path.string());
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

inline std::vector<std::string> read_lines(const std::filesystem::path& path) {
    std::vector<std::string> lines;
    for (auto&& line : read_file(path) | std::ranges::views::split('\n')) {
        if (line.empty()) continue;
        lines.emplace_back(line.begin(), line.end());
    }

    return lines;
}

inline std::vector<int> read_int(const std::filesystem::path& path) {
    std::vector<int> values;
    for (auto&& line : read_lines(path)) {
        int value {};
        const char* end = line.data() + line.size();
        // ReSharper disable once CppTooWideScopeInitStatement
        auto [ptr, ec] = std::from_chars(line.data(), end, value);
        if (ec != std::errc() || ptr != end) throw std::invalid_argument(line);
        values.push_back(value);
    }
    return values;
}