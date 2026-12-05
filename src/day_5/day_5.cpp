#include <algorithm>
#include <print>
#include <vector>
#include <string>
#include <unordered_set>

struct Button {
    char op;
    int value;
};


constexpr int POWER[] = {
    1, 10, 100, 1000, 10000, 100000
};

int countDigits(int x) {
    if (x == 0) return 1;
    int count = 0;
    while (x != 0) {
        x /= 10;
        ++count;
    }
    return count;
}

int apply(int x, const Button& b) {
    switch (b.op) {
        case '+': x = x * 10 + b.value; break; // append
        case '*': x *= b.value; break;
        case '/': x /= b.value; break;
        case 'o':
            x = std::stoi(std::format("{:o}", x));
            break;
        case 'b': x = (x - x % 10) / 10; break;
        default: // replace
            const int old_int = b.op - '0';
            for (int n = 0; n < countDigits(x); ++n) {
                const int p = POWER[n];
                if (x / p % 10 == old_int) {
                    x += (b.value - old_int) * p;
                }
            }
            break;
    }
    return x;
}

int part_1(const std::vector<Button>& buttons) {
    std::unordered_set current = { 0 };
    std::unordered_set visited = { 0 };

    for (int i = 0; i < 3; ++i) {
        std::unordered_set next = { 0 };
        for (int x : current) {
            for (const auto& b : buttons) {
                int y = apply(x, b);

                next.insert(y);
                visited.insert(y);
            }
        }
        current = next;
    }

    int total = 0;
    for (int n: visited) total += n;

    return total;
}

int part_2(const std::vector<Button>& buttons) {
    std::unordered_set current = { 0 };
    std::unordered_set visited = { 0 };

    for (int i = 0; i < 300; ++i) {
        std::unordered_set next = { 0 };
        for (int x : current) {
            for (const auto& b : buttons) {
                int y = apply(x, b);
                if (y > 9999) continue;

                next.insert(y);
                visited.insert(y);
            }
        }
        current = next;
    }

    int total = 0;
    for (int n: visited) total += n;

    return total;
}


int main() {
    const std::vector buttons = {
        // Button { '+', 9 },
        // Button { '*', 9 },
        // Button { '/', 2 },
        // Button { '0' + 1, 9 },
        // Button { 'o' },
        // Button { 'b' },

        // input
        Button { '0' + 0, 2 },
        Button { 'b' },
        Button { '+', 4 },
        Button { 'o' },
        Button { '0' + 1, 9 },
        Button { '/', 2 },
        Button { '*', 8 },
        Button { '*', 5 },
        Button { '+', 9 },
    };

    std::println("part 1: {}", part_1(buttons));
    std::println("part 2: {}", part_2(buttons));

    return 0;
}