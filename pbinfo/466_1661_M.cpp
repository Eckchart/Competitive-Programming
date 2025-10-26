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

    int a, b;
    cin >> a >> b;

    vector<vector<ull>> dp(a + 1, vector<ull>(b + 1));
    for (int i = 0; i <= a; ++i)
    {
        dp[0][i] = 1;
    }
    for (int j = 0; j <= b; ++j)
    {
        dp[0][j] = 1;
    }
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
        }
    }

    // '::' yeet.
    ::cout << dp[a][b];
}
