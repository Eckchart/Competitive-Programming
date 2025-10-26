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
const int MAX_X = 2e4;


inline int sq(const int a)
{
    return a * a;
}


// A circle with coords (xc, yc), and a point with coords (xp, yp) lies inside
// the circle with the aforementioned coords iff (xp - xc)^2 + (yp - yc)^2 < r^2,
// where 'r' is the radius of the circle, and *on* the (boundary of the) circle
// iff (xp - xc)^2 + (yp - yc)^2 = r^2.
inline bool is_inside_circle(const pii point, const pii circle, const int r)
{
    return sq(point.first - circle.first) + sq(point.second - circle.second) <= sq(r);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;

    list<array<int, 3>> circles;
    vector<int> xs, ys;
    for (int i = 0; i < n; ++i)
    {
        int x, r;
        cin >> x >> r;
        
        circles.push_back({x, r, i + 1});
        ys.emplace_back(r);
        xs.emplace_back(abs(x) + r);
    }
    circles.sort();
    sort(begin(xs), end(xs));
    sort(begin(ys), end(ys));

    int m;
    cin >> m;

    int nr_hit = 0, cur_point = 0;
    vector<int> res(n + 1, -1);
    bitset<2 * MAX_X + 1> was_del;
    while (m--)
    {
        ++cur_point;

        pii point;
        cin >> point.first >> point.second;

        if (abs(point.first) > xs.back())
        {
            continue;
        }
        if (abs(point.second) > ys.back())
        {
            continue;
        }
        if (was_del[point.first + MAX_X])
        {
            continue;
        }

        for (auto it = begin(circles); it != end(circles); )
        {
            if (is_inside_circle(point, {(*it)[0], 0}, (*it)[1]))
            {
                ++nr_hit;
                res[(*it)[2]] = cur_point;

                if (abs((*it)[0]) == xs.back())
                {
                    xs.pop_back();
                }
                if ((*it)[1] == ys.back())
                {
                    ys.pop_back();
                }

                for (int x = (*it)[0] - (*it)[1] + 1; x < (*it)[0] + (*it)[1]; ++x)
                {
                    was_del[x + MAX_X] = true;
                }

                it = circles.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    cout << nr_hit << "\n";
    for (int i = 1; i <= n; ++i)
    {
        cout << res[i] << " ";
    }
}
