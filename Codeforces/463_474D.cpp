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
const int MAX_NR_FLOWERS = 1e5, M = 1e9 + 7;


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    auto mod = [](const ll a) -> ll
    {
        return (a % M + M) % M;
    };

    // dp[i] = the answer to the problem for the interval [1, i].
    vector<ll> dp(MAX_NR_FLOWERS + 1, 1);
    auto precalc = [&](const int k) -> void
    {
        for (int len = 1; len <= MAX_NR_FLOWERS; ++len)
        {
            dp[len] = mod(dp[len - 1] + (len - k >= 0 ? dp[len - k] : 0));
        }
        partial_sum(begin(dp), end(dp), begin(dp), [&](const ll acc, const ll val) -> ll
        {
            return mod(acc + val);
        });
    };

    int t, k;
    cin >> t >> k;

    precalc(k);
    while (t--)
    {
        int a, b;
        cin >> a >> b;

        cout << mod(dp[b] - dp[a - 1]) << "\n";
    }
}
