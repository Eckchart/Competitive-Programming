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


inline int sq(const int a)
{
    return a * a;
}


inline bool is_good(const pii &cent1, const int circle_rad, const pii &cent2, const int ring_small_rad, const int ring_big_rad)
{
    const int sq_dist = sq(cent1.first - cent2.first) + sq(cent1.second - cent2.second);
    const bool c1 = sq(circle_rad - ring_big_rad) >= sq_dist && circle_rad >= ring_big_rad;
    const bool c2 = sq(ring_small_rad - circle_rad) >= sq_dist && ring_small_rad >= circle_rad;
    const bool c3 = sq(circle_rad + ring_big_rad) <= sq_dist;

    return c1 + c2 + c3;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int x[2], y[2], r[2], R[2];
    for (int i = 0; i < 2; ++i)
    {
        cin >> x[i] >> y[i] >> r[i] >> R[i];
    }

    int ans = 0;
    for (int i = 0; i < 2; ++i)
    {
        const pii cent(x[i], y[i]);
        
        for (const int radius : {r[i], R[i]})
        {
            const int other_idx = i ^ 1;
            const pii other_cent(x[other_idx], y[other_idx]);

            if (is_good(cent, radius, other_cent, r[other_idx], R[other_idx]))
            {
                ++ans;
            }
        }
    }

    cout << ans;
}
