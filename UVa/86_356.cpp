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
const int MAX_N = 15e1;
pii res[MAX_N + 1];


int sq(const int a)
{
    return a * a;
}


// 'r4_sq' is equal to the actual radius of the circle, squared, and then multiplied by 4 (i.e. 4 * (r^2)).
bool is_inside_circle(const pii &point, const pii &center, const int r4_sq)
{
    return 4 * (sq(point.first - center.first) + sq(point.second - center.second)) <= r4_sq;
}


void precalc()
{
    for (int n = 1; n <= MAX_N; ++n)
    {
        const pii center = {n + 1, n + 1};
        const int r4_sq = sq(2 * n - 1);

        int nr_seg = 0, nr_inside = 0;
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
            {
                const pii top_left = {i, j}, bot_right = {i + 1, j + 1};

                if (is_inside_circle(bot_right, center, r4_sq))
                {
                    ++nr_seg;
                    if (is_inside_circle(top_left, center, r4_sq))
                    {
                        ++nr_inside;
                        --nr_seg;
                    }
                }
            }
        }

        res[n] = {4 * nr_seg, 4 * nr_inside};
    }
}


int main()
{
    precalc();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;
    while (true)
    {
        cout << "In the case n = " << n << ", " << res[n].first << " cells contain segments of the circle.\n";
        cout << "There are " << res[n].second << " cells completely contained in the circle.\n";

        if (cin >> n)
        {
            cout << "\n";
        }
        else
        {
            return 0;
        }
    }
}
