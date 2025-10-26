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
const int MAX_COORD = 1e2, MAX_BRIGHTNESS = 1e1;
int sum_at_moment[MAX_COORD + 1][MAX_COORD + 1][MAX_BRIGHTNESS + 1],
    pref[MAX_COORD + 1][MAX_COORD + 1][MAX_BRIGHTNESS + 1];


inline int get_res(const pii top_left, const pii bot_right, const int moment)
{
    return pref[bot_right.first][bot_right.second][moment] + pref[top_left.first - 1][top_left.second - 1][moment]
           - pref[top_left.first - 1][bot_right.second][moment] - pref[bot_right.first][top_left.second - 1][moment];
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, q, c;
    cin >> n >> q >> c;

    while (n--)
    {
        int x, y, s;
        cin >> x >> y >> s;

        for (int moment = 0; moment <= c; ++moment)
        {
            sum_at_moment[y][x][moment] += (s + moment) % (c + 1);
        }
    }

    for (int moment = 0; moment <= c; ++moment)
    {
        for (int x = 1; x <= MAX_COORD; ++x)
        {
            for (int y = 1; y <= MAX_COORD; ++y)
            {
                pref[x][y][moment] = sum_at_moment[x][y][moment] + pref[x - 1][y][moment] + pref[x][y - 1][moment] - pref[x - 1][y - 1][moment];
            }
        }
    }
    
    while (q--)
    {
        int t, x1, y1, x2, y2;
        cin >> t >> x1 >> y1 >> x2 >> y2;
        t %= c + 1;

        cout << get_res({y1, x1}, {y2, x2}, t) << "\n";
    }
}
