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


int main()
{
    ifstream cin("log.in");
    ofstream cout("log.out");

    int n, t1, t2, t3;
    cin >> n >> t1 >> t2 >> t3;

    vector<pi> logs(n);
    for (auto &log : logs)
    {
        cin >> log.first >> log.second;
    }

    auto sq = [](const ll a) -> ll
    {
        return a * a;
    };

    vector<ll> dp(n);
    for (int i = 0; i < n; ++i)
    {
        dp[i] = (i ? dp[i - 1] : 0) + t3 * sq(logs[i].first - logs[i].second) + t1 * !!i;  // Don't do *any* reductions.
        for (int j = i - 1; ~j; --j)
        {
            if (logs[j].second != logs[j + 1].first)  // Can't do any reductions with *this* logarithm anymore.
            {
                break;
            }

            // Sequence of reductions in the interval [j, i].
            // Minimum BEFORE *this* seq. of reductions; cost of reductions; cost of converting into a real number;
            // cost of doing the product between the real number obtained from the logarithm obtained from the current
            // sequence of reductions, and the real number obtained in an optimal way before this sequence of reductions,
            // (i.e., using *only* logarithms in the interval [0, j - 1], for j >= 1); this cost is obviously *0* if the
            // current sequence of reductions encompasses all logarithms up until (and obviously *including*) 'i' (i.e.,
            // *all* logarithms in the range [0, i]).
            const ll cur_cost = (j ? dp[j - 1] : 0) + t2 * (i - j) + t3 * sq(logs[j].first - logs[i].second) + t1 * !!j;
            dp[i] = min(dp[i], cur_cost);
        }
    }

    cout << dp[n - 1];
}
