#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("recyclebin.in");
ofstream cout("recyclebin.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N;
    cin >> N;
    vector<int> nrs(N + 1);
    for (int i = 1; i <= N; ++i)
    {
        cin >> nrs[i];
    }

    auto my_log2 = [](const int nr) -> int
    {
        return 31 - __builtin_clz(nr);
    };

    const int max_del_len = 1 + my_log2(N);
    int ans{};
    vector<vector<int>> dp(1 << max_del_len, vector<int>(N + 1));
    for (int mask = 0; mask < (1 << max_del_len); ++mask)
    {
        for (int i = 1; i <= N; ++i)
        {
            int max_do_op(-2e9);
            for (int j = 0; j < max_del_len && i - (1 << j) >= 0; ++j)
            {
                if (mask & (1 << j))
                {
                    max_do_op = max(max_do_op, dp[mask & ~(1 << j)][i - (1 << j)]);
                }
            }
            ans = max(ans, dp[mask][i] = max({0, dp[mask][i - 1] + nrs[i], max_do_op}));
        }
    }
    cout << ans;
}
