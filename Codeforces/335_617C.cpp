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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
const ll INF = LLONG_MAX >> 1;


inline ll sq(const ll a)
{
    return a * a;
}


inline ll sq_dist(const pll &p1, const pll &p2)
{
    return sq(p1.first - p2.first) + sq(p1.second - p2.second);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    ll x1, y1, x2, y2;
    cin >> n >> x1 >> y1 >> x2 >> y2;

    vector<pll> flowers(n);
    for (pll &flower : flowers)
    {
        cin >> flower.first >> flower.second;
    }
    flowers.push_back({x1, y1});
    
    array<ll, 2> res_sq_rad{INF, INF};
    for (const auto &to_extend_to_flower : flowers)
    {
        array<ll, 2> cur_sq_rad{sq_dist({x1, y1}, to_extend_to_flower), 0};

        for (const auto &to_check_flower : flowers)
        {
            // If already in at least one of the 2 circles which are
            // currently being constructed in this iteration, skip.
            if (sq_dist({x1, y1}, to_check_flower) <= cur_sq_rad[0] || sq_dist({x2, y2}, to_check_flower) <= cur_sq_rad[1])
            {
                continue;
            }

            // Otherwise, we need to extend the second circle to include this point
            // (flower), which will (obviously) be exactly on its border.
            cur_sq_rad[1] = sq_dist({x2, y2}, to_check_flower);
        }
        if (cur_sq_rad[0] + cur_sq_rad[1] < res_sq_rad[0] + res_sq_rad[1])
        {
            res_sq_rad = cur_sq_rad;
        }
    }

    cout << res_sq_rad[0] + res_sq_rad[1];
}

