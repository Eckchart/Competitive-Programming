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
    ifstream cin("smax.in");
    ofstream cout("smax.out");

    int n;
    cin >> n;

    vector<int> nrs(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> nrs[i];
    }

    vector<ll> dp(n + 1);
    // PULL DP (seems *much* more intuitive/easy-to-use here than push dp...).
    for (int i = 1; i <= n; ++i)
    {
        dp[i] = max(dp[i], dp[i - 1]);
        if (i > 1)
        {
            dp[i] = max(dp[i], dp[i - 2] + nrs[i]);
        }
    }

    cout << dp[n];
}
