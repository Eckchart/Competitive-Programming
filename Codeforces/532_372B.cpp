#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int n, m, q;
    cin >> n >> m >> q;
    vector<string> grid(n);
    for (auto &row : grid)
    {
        cin >> row;
    }

    vector<vector<int>> pref2d(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            pref2d[i][j] = (grid[i - 1][j - 1] == '1') + pref2d[i][j - 1] + pref2d[i - 1][j] - pref2d[i - 1][j - 1];
        }
    }

    auto get_2dsum = [&](const int x1, const int y1, const int x2, const int y2) -> int
    {
            /* assert(x1 <= x2 && y1 <= y2); */
        return pref2d[x2][y2] - pref2d[x1 - 1][y2] - pref2d[x2][y1 - 1] + pref2d[x1 - 1][y1 - 1];
    };

    // Precalculate all possible answers.
    vector<vector<vector<vector<int>>>> dp(n + 2, vector<vector<vector<int>>>(m + 2, vector<vector<int>>(n + 2, vector<int>(m + 2))));
    // Notice how the order in which we go from a state to the next one *is* important, since, e.g., for these current recurrence relations
    // we couldn't have made the transitions (from a state to the next one) like:
    /*
    for (int x1 = 1; x1 <= n; ++x1)
    {
        for (int y1 = 1; y1 <= m; ++y1)
        {
            for (int x2 = x1; x2 <= n; ++x2)
            {
                for (int y2 = y1; y2 <= m; ++y2)
                {
                    // DO RECURRENCE RELATIONS CALCULATIONS HERE.
                }
            }
        }
    }
    because, then, we would visit uncomputed/unvisited states!
    */
    for (int dx = 0; dx < n; ++dx)
    {
        for (int dy = 0; dy < m; ++dy)
        {
            for (int x = 1; x + dx <= n; ++x)
            {
                for (int y = 1; y + dy <= m; ++y)
                {
                    // We want to obtain the nr. of good rectangles beginning at, or after, coords. (x, y),
                    // and ending at, or before, coords. (x + dx, y + dy) (i.e. the nr. of good rectangles *wholly* contained
                    // in the rectangle having coords. (x, y), (x + dx, y + dy)).

                    // Check if the "big" rectangle (beginning and ending, respectively) at coords. (x, y), (x + dx, y + dy) itself is good.
                    dp[x][y][x + dx][y + dy] = get_2dsum(x, y, x + dx, y + dy) == 0;

                    // Add the nr. of good rectangles beginning at, or after, coords. (x, y), and *NOT* ending at coords. (x + dx, y + dy).
                    dp[x][y][x + dx][y + dy] += dp[x][y][x + dx - 1][y + dy] + dp[x][y][x + dx][y + dy - 1] - dp[x][y][x + dx - 1][y + dy - 1];

                    // Add the nr. of good rectangles *NOT* beginning at coords. (x, y), and ending at, or before, coords. (x + dx, y + dy).
                    dp[x][y][x + dx][y + dy] += dp[x + 1][y][x + dx][y + dy] + dp[x][y + 1][x + dx][y + dy] - dp[x + 1][y + 1][x + dx][y + dy];

                    // We have added the nr. of good rectangles *NOT* beginning at coords. (x, y), and *NOT* ending at
                    // coords. (x + dx, y + dy) *twice*, so we need to subtract that amount from the final result:

                    // Subtract the amount of good rectangles beginning at, or after, coords. (x + 1, y), and *NOT* ending at coords. (x + dx, y + dy).
                    dp[x][y][x + dx][y + dy] -= dp[x + 1][y][x + dx - 1][y + dy] + dp[x + 1][y][x + dx][y + dy - 1] - dp[x + 1][y][x + dx - 1][y + dy - 1];

                    // Subtract the amount of good rectangles beginning at, or after, coords. (x, y + 1), and *NOT* ending at coords. (x + dx, y + dy).
                    dp[x][y][x + dx][y + dy] -= dp[x][y + 1][x + dx - 1][y + dy] + dp[x][y + 1][x + dx][y + dy - 1] - dp[x][y + 1][x + dx - 1][y + dy - 1];

                    // We have subtracted the nr. of good rectangles beginning at, or after, coords. (x + 1, y + 1), and *NOT*
                    // ending at coords. (x + dx, y + dy) *twice*, so we need to add back that amount to the final result.
                    dp[x][y][x + dx][y + dy] += dp[x + 1][y + 1][x + dx - 1][y + dy] + dp[x + 1][y + 1][x + dx][y + dy - 1] - dp[x + 1][y + 1][x + dx - 1][y + dy - 1];
                }
            }
        }
    }
    while (q--)
    {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        cout << dp[a][b][c][d] << "\n";
    }
}
