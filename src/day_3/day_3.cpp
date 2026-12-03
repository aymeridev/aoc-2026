#include <iostream>
#include <vector>
#include "io_utils.hpp"

using Board = std::vector<std::vector<bool>>;


namespace {

    struct Point {
        int x;
        int y;

        Point operator-(const Point& other) const {
            return { .x = x - other.x, .y = y - other.y };
        }

        Point operator+(const Point& other) const {
            return { .x = x + other.x, .y = y + other.y };
        }

        bool operator==(const Point & tree) const = default;
    };

    bool has_tree(const std::vector<std::string>& input, const std::size_t x, const std::size_t y) {
        if (x < 0 || y < 0 || x >= input.size() || y >= input.size()) return false;
        return input[y].at(x) == '#';
    }

    int part_1(const std::vector<std::string>& input) {
        int total = 0;
        const auto size = input.size();
        for (std::size_t y = 0; y < size; ++y) {
            for (std::size_t x = 0; x < size; ++x) {
                for (std::size_t i = 1; i < std::min(size - y, size - x); ++i) {
                    if (has_tree(input, x, y)
                        && has_tree(input, x + i, y)
                        && has_tree(input, x, y + i)
                        && has_tree(input, x + i, y + i)) total++;
                }
            }
        }
        return total;
    }



    int part_2(const std::vector<std::string>& input) {
        Board board;
        for (auto& line: input) {
            auto row = std::vector<bool>{};
            for (const auto c: line) {
                row.emplace_back(c == '#');
            }
            board.emplace_back(std::move(row));
        }

        std::vector<Point> trees {};
        int total = 0;
        const auto height = board.size(), width = board[0].size();
        for (std::size_t y = 0; y < height; ++y) {
            for (std::size_t x = 0; x < width; ++x) {
                if (board[y][x]) trees.emplace_back(x, y);
            }
        }

        for (const auto& tree : trees) {
            for (const auto& other_tree : trees) {
                if (tree == other_tree) continue;
                auto direction = other_tree - tree;
                Point current = tree;
                bool ok = true;
                for (int i = 0; i < 3; ++i) {
                    auto new_point = current + direction;
                    if ((new_point.x < 0 || new_point.y < 0 || new_point.x >= width || new_point.y >= height)
                        || !board[current.y + direction.y][current.x + direction.x]) {
                        ok = false;
                        break;
                    }
                    current = current + direction;
                    direction = {-direction.y, direction.x};
                }
                if (ok) total++;
            }
        }
        return total / 4;
    }
}

int main() {
    const auto input = read_lines(INPUT_FILE);
    std::cout << "part 1 : " << part_1(input) << '\n';
    std::cout << "part 2 : " << part_2(input) << '\n';
    return EXIT_SUCCESS;
}
