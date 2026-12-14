#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <print>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

enum class facing : uint8_t { UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3 };
array<array<int, 2>, 4> delta{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};
enum class turn { LEFT, STRAIGHT, RIGHT };

void part1() {
    ifstream input{"input/input13"};
    vector<string> tracksmap;
    for (string line; getline(input, line);) {
        tracksmap.push_back(line);
    }
    input.close();
    vector<tuple<size_t, size_t, facing, turn>> carts;
    for (size_t i = 0; i < tracksmap.size(); ++i) {
        for (size_t j = 0; j < tracksmap[i].size(); ++j) {
            if (tracksmap[i][j] == '^') {
                carts.push_back({i, j, facing::UP, turn::LEFT});
            } else if (tracksmap[i][j] == '>') {
                carts.push_back({i, j, facing::RIGHT, turn::LEFT});
            } else if (tracksmap[i][j] == 'v') {
                carts.push_back({i, j, facing::DOWN, turn::LEFT});
            } else if (tracksmap[i][j] == '<') {
                carts.push_back({i, j, facing::LEFT, turn::LEFT});
            }
        }
    }
    sort(carts.begin(), carts.end(), [](auto& lhs, auto& rhs) { return pair{get<0>(lhs), get<1>(lhs)} < pair{get<0>(rhs), get<1>(rhs)}; });
    bool crash = false;
    while (true) {
        sort(carts.begin(), carts.end(),
             [](auto& lhs, auto& rhs) { return pair{get<0>(lhs), get<1>(lhs)} < pair{get<0>(rhs), get<1>(rhs)}; });
        for (auto& cart : carts) {
            auto& [r, c, f, t] = cart;
            if (tracksmap[r][c] == '+') {
                switch (t) {
                case turn::LEFT:
                    f = static_cast<facing>((static_cast<uint8_t>(f) + 4 - 1) % 4);
                    t = turn::STRAIGHT;
                    break;
                case turn::RIGHT:
                    f = static_cast<facing>((static_cast<uint8_t>(f) + 1) % 4);
                    t = turn::LEFT;
                    break;
                case turn::STRAIGHT: t = turn::RIGHT; break;
                }
            } else if (tracksmap[r][c] == '\\') {
                if (f == facing::UP || f == facing::DOWN) {
                    f = f == facing::UP ? facing::LEFT : facing::RIGHT;
                } else {
                    f = f == facing::RIGHT ? facing::DOWN : facing::UP;
                }

            } else if (tracksmap[r][c] == '/') {
                if (f == facing::UP || f == facing::DOWN) {
                    f = f == facing::UP ? facing::RIGHT : facing::LEFT;
                } else {
                    f = f == facing::RIGHT ? facing::UP : facing::DOWN;
                }
            }

            auto [dr, dc] = delta[static_cast<uint8_t>(f)];
            auto tr       = r + dr;
            auto tc       = c + dc;

            auto crashfind = find_if(carts.begin(), carts.end(), [tr, tc](auto& ca) { return get<0>(ca) == tr && get<1>(ca) == tc; });

            if (crashfind != carts.end()) {
                crash = true;
                println("{},{}", get<1>(*crashfind), get<0>(*crashfind));
                break;
            }
            r = tr;
            c = tc;
        }
        if (crash)
            break;
    }
}

void part2() {
    ifstream input{"input/input13"};
    vector<string> tracksmap;
    for (string line; getline(input, line);) {
        tracksmap.push_back(line);
    }
    input.close();
    vector<tuple<size_t, size_t, facing, turn>> carts;
    for (size_t i = 0; i < tracksmap.size(); ++i) {
        for (size_t j = 0; j < tracksmap[i].size(); ++j) {
            if (tracksmap[i][j] == '^') {
                carts.push_back({i, j, facing::UP, turn::LEFT});
            } else if (tracksmap[i][j] == '>') {
                carts.push_back({i, j, facing::RIGHT, turn::LEFT});
            } else if (tracksmap[i][j] == 'v') {
                carts.push_back({i, j, facing::DOWN, turn::LEFT});
            } else if (tracksmap[i][j] == '<') {
                carts.push_back({i, j, facing::LEFT, turn::LEFT});
            }
        }
    }
    sort(carts.begin(), carts.end(), [](auto& lhs, auto& rhs) { return pair{get<0>(lhs), get<1>(lhs)} < pair{get<0>(rhs), get<1>(rhs)}; });
    bool crash = false;
    while (true) {
        sort(carts.begin(), carts.end(),
             [](auto& lhs, auto& rhs) { return pair{get<0>(lhs), get<1>(lhs)} < pair{get<0>(rhs), get<1>(rhs)}; });
        auto n = carts.size();
        unordered_set<size_t> crashed_inx;
        for (size_t i = 0; i < n; ++i) {
            if (crashed_inx.contains(i))
                continue;
            auto& [r, c, f, t] = carts[i];
            if (tracksmap[r][c] == '+') {
                switch (t) {
                case turn::LEFT:
                    f = static_cast<facing>((static_cast<uint8_t>(f) + 4 - 1) % 4);
                    t = turn::STRAIGHT;
                    break;
                case turn::RIGHT:
                    f = static_cast<facing>((static_cast<uint8_t>(f) + 1) % 4);
                    t = turn::LEFT;
                    break;
                case turn::STRAIGHT: t = turn::RIGHT; break;
                }
            } else if (tracksmap[r][c] == '\\') {
                if (f == facing::UP || f == facing::DOWN) {
                    f = f == facing::UP ? facing::LEFT : facing::RIGHT;
                } else {
                    f = f == facing::RIGHT ? facing::DOWN : facing::UP;
                }

            } else if (tracksmap[r][c] == '/') {
                if (f == facing::UP || f == facing::DOWN) {
                    f = f == facing::UP ? facing::RIGHT : facing::LEFT;
                } else {
                    f = f == facing::RIGHT ? facing::UP : facing::DOWN;
                }
            }

            auto [dr, dc] = delta[static_cast<uint8_t>(f)];
            auto tr       = r + dr;
            auto tc       = c + dc;

            auto crashfind = find_if(carts.begin(), carts.end(), [tr, tc](auto& ca) { return get<0>(ca) == tr && get<1>(ca) == tc; });

            if (crashfind != carts.end()) {
                crashed_inx.insert(i);
                crashed_inx.insert(crashfind - carts.begin());
            } else {
                r = tr;
                c = tc;
            }
        }
        vector<tuple<size_t, size_t, facing, turn>> tmp_carts;
        for (size_t i = 0; i < n; ++i) {
            if (!crashed_inx.contains(i)) {
                tmp_carts.push_back(carts[i]);
            }
        }
        carts = std::move(tmp_carts);
        if (carts.size() == 1) {
            println("{},{}", get<1>(carts[0]), get<0>(carts[0]));
            break;
        }
    }
}

int main() {
    part1();
    part2();
    return 0;
}
