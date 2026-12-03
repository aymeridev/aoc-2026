#include <iostream>
#include <vector>
#include "io_utils.hpp"

typedef std::vector<std::vector<bool>> Board;

namespace {

    int count_squares(const Board& board, int x, int y) {
        const auto size_to_check = std::min(board.size() - y, board[0].size() - x);
        int squares = 0;
        for (std::size_t i = 1; i < size_to_check; ++i) {
            if (board[y][x] && board[y][x + i] && board[y + i][x] && board[y + i][x + i]) squares++;
        }
        return squares;
    }

    int part_1(const Board& board) {
        int total = 0;
        for (std::size_t y = 0; y < board.size(); ++y) {
            for (std::size_t x = 0; x < board[0].size(); ++x) {
                for (std::size_t i = 1; i < std::min(board.size() - y, board[0].size() - x); ++i) {
                    if (board[y][x] && board[y][x + i] && board[y + i][x] && board[y + i][x + i]) total++;
                }
            }
        }
        return total;
    }
    void part_2(Board board);
}

int main() {
    Board board;
    for (auto& line: read_lines(INPUT_FILE)) {
        auto row = std::vector<bool>{};
        for (const auto c: line) {
            row.emplace_back(c == '#');
        }
        board.emplace_back(std::move(row));
        std::cout << line << '\n';
    }
    std::cout << "part 1 : " << part_1(board) << '\n';
    return EXIT_SUCCESS;
}
