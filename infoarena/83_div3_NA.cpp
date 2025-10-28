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
ifstream cin("div3.in");
ofstream cout("div3.out");
#endif
const int M = 4001;


int main()
{
    int N, K;
    ::cin >> N >> K;
    vector<int> digs(N);
    for (auto &dig : digs)
    {
        ::cin >> dig;
    }
    vector<vector<int>> dp(2, vector<int>(3));
    for (const int dig : digs)
    {
        ++dp[1][dig % 3];
    }
    for (int i = 2; i <= K; ++i)
    {
        for (int rem = 0; rem < 3; ++rem)
        {
            dp[i & 1][rem] = 0;  // Reset.
        }
        for (const int cur_dig : digs)
        {
            for (int last_rem = 0; last_rem < 3; ++last_rem)
            {
                const int cur_rem = (last_rem + cur_dig) % 3;
                // This like half push-dp, half pull-dp ;p
                dp[i & 1][cur_rem] = (dp[i & 1][cur_rem] + dp[(i - 1) & 1][last_rem]) % M;
            }
        }
    }
    ::cout << dp[K & 1][0];
}
