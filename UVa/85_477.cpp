#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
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
const LD eps = 1e-9;


int real_compare(const LD a, const LD b)
{
    if (fabsl(a - b) <= eps)
    {
        return 0;
    }
    return a < b ? -1 : 1;
}


inline LD sq(const LD a)
{
    return a * a;
}


bool is_inside_circle(const pld &point, const array<LD, 4> &fig_coords)
{
    const pld circle_center = {fig_coords[0], fig_coords[1]};
    const LD radius = fig_coords[2];
    return real_compare(sq(point.first - circle_center.first) + sq(point.second - circle_center.second), sq(radius)) == -1;
}


bool is_inside_rect(const pld &point, const array<LD, 4> &fig_coords)
{
    const pld top_left = {fig_coords[0], fig_coords[1]};
    const pld bot_right = {fig_coords[2], fig_coords[3]};

    // One can easily see that this returns true iff all the 4 'real_compare' functions return -1 (since -1 - 1 - 1- 1 = -4);
    // if even 1 of them returns 0 or 1, it's obvious that it's impossible for the sum to "reach" -4.
    return real_compare(top_left.first, point.first) + real_compare(point.first, bot_right.first)
           + real_compare(bot_right.second, point.second) + real_compare(point.second, top_left.second) == -4;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    vector<pair<char, array<LD, 4>>> figs;
    char figure_type;
    while (true)
    {
        cin >> figure_type;
        if (figure_type == '*')
        {
            break;
        }

        switch (figure_type)
        {
        case 'r':  // rectangle
        {
            array<LD, 4> coords;
            for (int i = 0; i < 4; ++i)
            {
                cin >> coords[i];
            }
            figs.push_back({figure_type, coords});

            break;
        }

        default:  // circle
        {
            array<LD, 4> coords;
            for (int i = 0; i < 3; ++i)
            {
                cin >> coords[i];
            }
            figs.push_back({figure_type, coords});
        }
        }
    }

    pld point;
    int nr_figures = figs.size();
    for (int point_idx = 1; ; ++point_idx)
    {
        cin >> point.first >> point.second;
        // It actually returns false if you leave the '9999.9's as doubles (and the `point`'s coordinates
        // of type long double).
        if (point.first == 9999.9L && point.second == 9999.9L)
        {
            return 0;
        }

        bool contained_in_any_figs = false;
        for (int i = 0; i < nr_figures; ++i)
        {
            const char &type = figs[i].first;
            const array<LD, 4> &fig_coords = figs[i].second;

            if (type == 'r' && is_inside_rect(point, fig_coords))
            {
                contained_in_any_figs = true;
                cout << "Point " << point_idx << " is contained in figure " << i + 1 << "\n";
            }
            else if (type == 'c' && is_inside_circle(point, fig_coords))
            {
                contained_in_any_figs = true;
                cout << "Point " << point_idx << " is contained in figure " << i + 1 << "\n";
            }
        }
        if (!contained_in_any_figs)
        {
            cout << "Point " << point_idx << " is not contained in any figure\n";
        }
    }
}
