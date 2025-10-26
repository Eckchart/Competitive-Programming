#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    map<int, map<int, map<int, int>>> coords_3d;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, z;
        cin >> x >> y >> z;
        coords_3d[x][y][z] = i;
    }

    auto display_cur_dim_pairings = [&](const vector<int> &cur_dim_pairings) -> int
    {
        int len = cur_dim_pairings.size();
        for (int i = 0; i + 1 < len; i += 2)
        {
            cout << cur_dim_pairings[i] << " " << cur_dim_pairings[i + 1] << "\n";
        }

        return len % 2 ? cur_dim_pairings.back() : -1;
    };

    auto solve_1d = [&](const map<int, int> &coords_1d) -> int
    {
        vector<int> cur_to_display;
        for (const auto &coord_1d : coords_1d)
        {
            cur_to_display.emplace_back(coord_1d.second);
        }

        return display_cur_dim_pairings(cur_to_display);
    };

    auto solve_2d = [&](const map<int, map<int, int>> &coords_2d) -> int
    {
        vector<int> remainders;
        for (const auto &coord_2d : coords_2d)
        {
            const int cand_remainder = solve_1d(coord_2d.second);
            if (cand_remainder != -1)
            {
                remainders.emplace_back(cand_remainder);
            }
        }

        return display_cur_dim_pairings(remainders);
    };

    auto solve_3d = [&](const map<int, map<int, map<int, int>>> &coords_3d) -> void
    {
        vector<int> remainders;
        for (const auto &coord_3d : coords_3d)
        {
            const int cand_remainder = solve_2d(coord_3d.second);
            if (cand_remainder != -1)
            {
                remainders.emplace_back(cand_remainder);
            }
        }

        display_cur_dim_pairings(remainders);
    };

    solve_3d(coords_3d);
}

