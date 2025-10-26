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
const int M = 1e9 + 7;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, k;
        cin >> n >> k;

        static const auto add = [](const ll a) -> ll
        {
            if (a >= M)
            {
                return a - M;
            }
            return a;
        };

        // dp[1][j] = 1, 0 <= j <= n;
        // dp[i][0] = 1, 1 <= i <= k, and i % 2 != k % 2;
        // dp[i][n] = 1, 1 <= i <= k, and i % 2 == k % 2.
        vector<vector<ll>> dp(2, vector<ll>(n + 1, 1));
        for (int i = 2; i <= k; ++i)
        {
            if (i % 2 == k % 2)  // dir == right
            {
                for (int j = n - 1; ~j; --j)
                {
                    dp[i & 1][j] = add(dp[i & 1 ^ 1][j] + dp[i & 1][j + 1]);
                }
            }
            else  // dir == left
            {
                for (int j = 1; j <= n; ++j)
                {
                    dp[i & 1][j] = add(dp[i & 1 ^ 1][j] + dp[i & 1][j - 1]);
                }
            }
        }

        cout << dp[k & 1][0] << '\n';
    }
}
