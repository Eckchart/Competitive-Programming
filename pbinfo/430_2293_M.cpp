#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector<int> nrs(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> nrs[i];
    }
    
    vector<vector<int>> dp(n + 1, vector<int>(n + 1));
    for (int i = n; i >= 1; --i)
    {
        dp[i][i] = n * nrs[i];
        for (int j = i + 1; j <= n; ++j)
        {
            dp[i][j] = max((n - (j - i)) * nrs[i] + dp[i + 1][j], (n - (j - i)) * nrs[j] + dp[i][j - 1]);
        }
    }

    cout << dp[1][n];
}
