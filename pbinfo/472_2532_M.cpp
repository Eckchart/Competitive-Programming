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
const int M = 666013;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, S;
    cin >> N >> S;

    auto mod = [&](const int a) -> int
    {
        return (a % M + M) % M;
    };

    vector<vector<int>> dp(2, vector<int>(S + 1));
    // 'dp[1].assign(min(10, S + 1), 1)', is wrong if S + 1 > 10, because it also *changes*
    // the size of the vector 'dp[1]'!!
    for (int sum = 1; sum <= min(9, S); ++sum)
    {
        dp[1][sum] = 1;
    }
    bool cur_line = 0;
    for (int nr_digs = 2; nr_digs <= N; ++nr_digs, cur_line ^= 1)
    {
        for (int digs_sum = 1; digs_sum <= S; ++digs_sum)
        {
            dp[cur_line][digs_sum] = mod(dp[cur_line][digs_sum - 1] + dp[1 ^ cur_line][digs_sum] - (digs_sum - 10 < 0 ? 0 : dp[1 ^ cur_line][digs_sum - 10]));
        }
    }

    cout << dp[N & 1][S];
}
