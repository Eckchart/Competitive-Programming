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
const int MAX_VAL = 1e2;
const LL INF = 1e18;
int n, m, k;
vector<int> c;
vector<vector<LL>> p;
LL dp[MAX_VAL + 1][MAX_VAL + 1][MAX_VAL + 2];


// DP - Consecutive Ranges...?
// Complexity: O(n * m^2 * k) (Search space is O(n * m * k), and every "search" is O(m) (worst case),
// because of the 'for' block, so O(n * m * k) * O(m) = O(n * m^2 * k).)
// Note: See editorial for O(n * m * k) solution (it's quite a simple and straightforward change from the
// O(n * m^2 * k) solution :) ).
LL solve(const int cur_idx, const int last_beauty, const int last_color)
{
    if (cur_idx == n + 1)
    {
        return last_beauty == k ? 0 : INF;
    }

    LL &res = dp[cur_idx][last_beauty][last_color];
    if (res != -1)
    {
        return res;
    }
    
    if (c[cur_idx])
    {
        res = solve(cur_idx + 1, last_beauty + (c[cur_idx] != last_color), c[cur_idx]);
    }
    else
    {
        res = INF;
        for (int color = 1; color <= m; ++color)
        {
            res = min(res, p[cur_idx][color] + solve(cur_idx + 1, last_beauty + (color != last_color), color));
        }
    }

    return res;
}


int main()
{
    memset(dp, -1, sizeof dp);
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> m >> k;

    c.resize(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
    }
    p.resize(n + 1, vector<LL>(m + 1));
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            cin >> p[i][j];
        }
    }

    LL ans = solve(1, 0, m + 1);
    cout << (ans == INF ? -1 : ans);
}
