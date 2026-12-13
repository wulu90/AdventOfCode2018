#include <algorithm>
#include <charconv>
#include <fstream>
#include <limits>
#include <print>
#include <ranges>
#include <string>
#include <vector>
using namespace std;

void part1_2() {
    ifstream input{"input/input06"};
    vector<pair<int, int>> coord_vec;
    for (string line; getline(input, line);) {
        auto coord = line | views::split(", "sv) | views::transform([](auto&& sub_r) -> int {
                         int num;
                         from_chars(sub_r.data(), sub_r.data() + sub_r.size(), num);
                         return num;
                     }) |
                     ranges::to<vector<int>>();
        // println("{},{}", coord[0], coord[1]);
        coord_vec.push_back({coord[0], coord[1]});
    }
    // println("{}", coord_vec);
    int min_x = numeric_limits<int>::max();
    int max_x = 0;
    int min_y = numeric_limits<int>::max();
    int max_y = 0;

    for (auto [x, y] : coord_vec) {
        min_x = min(min_x, x);
        max_x = max(max_x, x);
        min_y = min(min_y, y);
        max_y = max(max_y, y);
    }

    vector<int> cloest_vec(coord_vec.size());
    for (int i = min_x; i <= max_x; ++i) {
        for (int j = min_y; j <= max_y; ++j) {
            vector<int> dist_vec;
            for (auto [x, y] : coord_vec) {
                dist_vec.push_back(abs(x - i) + abs(y - j));
            }
            auto min_dist_it    = ranges::min_element(dist_vec);
            auto min_dist_count = count(dist_vec.begin(), dist_vec.end(), *min_dist_it);
            if (min_dist_count == 1) {
                ++cloest_vec[min_dist_it - dist_vec.begin()];
            }
        }
    }
    int max_cloest = 0;
    for (size_t i = 0; i < coord_vec.size(); ++i) {
        auto [x, y] = coord_vec[i];
        if (x == min_x || x == max_x || y == min_y || y == max_y) {
            continue;
        }
        max_cloest = max(max_cloest, cloest_vec[i]);
    }

    println("{}", max_cloest);

    int all_less10000=0;
    // 200= 10000/50, 50 is input size
    for(int i=(min_x+max_x)/2-200;i<=(min_x+max_x)/2+200;++i){
        for(int j=(min_y+max_y)/2-200;j<=(min_y+max_y)/2+200;++j){
            int dist_sum=0;
            for(auto [x,y]:coord_vec){
                dist_sum+=abs(x-i)+abs(y-j);
            }
            if(dist_sum<10000){
                ++all_less10000;
            }
        }
    }
    println("{}", all_less10000);

}

int main() {
    part1_2();
    return 0;
}
