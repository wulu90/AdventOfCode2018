#include <algorithm>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

pair<tuple<int, int, int>, int> parse_pos_range(const string& str) {
    int a, b, c, d;
    sscanf(str.data(), "pos=<%d,%d,%d>, r=%d", &a, &b, &c, &d);
    return {{a, b, c}, d};
}

void part1() {
    ifstream input("input/input23");
    vector<pair<tuple<int, int, int>, int>> nanobots;

    for (string line; getline(input, line);) {
        nanobots.push_back(parse_pos_range(line));
    }

    auto largest        = ranges::max_element(nanobots, [](const auto& t1, const auto& t2) { return t1.second < t2.second; });
    auto in_range_count = ranges::count_if(nanobots, [&largest](auto& t) {
        return abs(get<0>(t.first) - get<0>(largest->first)) + abs(get<1>(t.first) - get<1>(largest->first)) +
                   abs(get<2>(t.first) - get<2>(largest->first)) <=
               largest->second;
    });
    println("{}", in_range_count);
}

int main() {
    part1();
    return 0;
}
