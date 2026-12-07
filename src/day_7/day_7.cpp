#include <string>
#include <print>
#include <ranges>
#include <variant>
#include <unordered_map>
#include <stdexcept>

#include "io_utils.hpp"

enum class Type {
    AT,
    FROM,
    BETWEEN
};

struct Location {
    Type type = Type::AT;
    std::variant<std::monostate, int, std::string> a;
    std::variant<std::monostate, int, std::string> b;
    std::optional<std::string> from;
};

struct Position {
    int x;
    int y;
};

Position calculate(
    std::unordered_map<std::string, Location>& locations,
    std::unordered_map<std::string, std::optional<Position>>& locations_pos,
    const std::string& location) {
    auto v = locations[location];
    switch (v.type) {
        case Type::AT: {
            return Position {
                *std::get_if<int>(&v.a),
                *std::get_if<int>(&v.b),
            };
            break;
        }
        case Type::FROM: {
            if (!v.from) throw std::invalid_argument("invalid from");
            const auto& from_k = v.from.value();
            if (!locations_pos[from_k]) {
                locations_pos[from_k] = calculate(locations, locations_pos, from_k);
            }
            const auto& from_pos = locations_pos[from_k].value();
            return Position {
                from_pos.x + *std::get_if<int>(&v.a),
                from_pos.y + *std::get_if<int>(&v.b)
            };
            break;
        }
        case Type::BETWEEN: {
            const auto& a_k = *std::get_if<std::string>(&v.a);
            const auto& a_pos = locations_pos[a_k] = locations_pos[a_k] ?
                locations_pos[a_k]
                    : calculate(locations, locations_pos, a_k);

            const auto& b_k = *std::get_if<std::string>(&v.b);

            const auto& b_pos = locations_pos[b_k] = locations_pos[b_k] ?
                locations_pos[b_k]
                :  calculate(locations, locations_pos, b_k);


            return Position {
                (a_pos.value().x + b_pos.value().x) / 2,
                (a_pos.value().y + b_pos.value().y) / 2
                };

            break;
        }

    }
}


int main() {
    std::unordered_map<std::string, Location> locations = {
        // { "A", { Type::AT, 10606, 13707, }},
        // { "B", { Type::FROM, 17, -161, "A" }},
        // { "C", { Type::FROM, -91, 60, "D" }},
        // { "E", { Type::AT, 10379, 13888 }},
        // { "B", { Type::FROM, 0, 0, "H" }},
        // { "SHOVEL", {Type::BETWEEN, "F", "C" }},
        // { "F", { Type::AT, 9960, 13817 }},
        // { "D", {Type::BETWEEN, "E", "B" }},
    };

    for (const auto& line: read_lines(INPUT_FILE)) {
        std::istringstream ss(line);
        std::string chunk;

        auto loc = Location {};

        std::getline(ss, chunk, ' ');
        std::string id = chunk;
        while (std::getline(ss, chunk, ' ')) {
            if (chunk == "at") loc.type = Type::AT;
            else if (chunk == "from") loc.type = Type::FROM;
            else if (chunk == "between") loc.type = Type::BETWEEN;
            else if (auto comma = chunk.find(','); comma != std::string::npos) {
                loc.a = std::stoi(chunk.substr(0, comma));
                loc.b = std::stoi(chunk.substr(comma + 1));
            }
            else if (loc.type == Type::FROM) loc.from = chunk;
            else if (loc.type == Type::BETWEEN && chunk != "and") {
                if (std::holds_alternative<std::monostate>(loc.a)) {
                    loc.a = chunk;
                } else {
                    loc.b = chunk;
                }
            }
        }
        locations[id] = loc;
    }

    std::unordered_map<std::string, std::optional<Position>> locations_pos = {};

    for (const auto &key: locations | std::views::keys) {
        locations_pos[key] = std::nullopt;
    }

    auto pos = calculate(locations, locations_pos, "SHOVEL");
    std::println("{},{}", pos.x, pos.y);

}