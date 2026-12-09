#include <print>
#include <algorithm>
#include <string>

#include "io_utils.hpp"

int main() {
    auto input = read_lines(INPUT_FILE);
    for (auto& line : input) {
        line.erase(0, line.find(": ") + 2);
        std::println("{}", line);
    }
    const std::string seed = input[0];
    const std::size_t start = std::stoi(input[1]);
    const int length = std::stoi(input[2]);

    std::string password = seed;

    int copy_p = 0;
    int copy_l = 1;
    while (password.size() < start + length) {
        std::string rev = password.substr(copy_p, copy_l);
        std::ranges::reverse(rev);
        password += rev;
        copy_p++;
        copy_l++;
    }


    std::println("{}", password);

    std::string answer = password.substr(start - 1, length);

    std::println("{}", answer);

    return 0;
}
