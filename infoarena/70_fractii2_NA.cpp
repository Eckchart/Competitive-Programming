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
ifstream cin("fractii2.in");
ofstream cout("fractii2.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int p, N;
    cin >> p >> N;

    if (p == 1)
    {
        // 1, 2, 3, 4, 5, ..., N - 1, N - 1.
        for (int i = 1; i < N; ++i)
        {
            cout << i << " ";
        }
        cout << N - 1;
        return 0;
    }
    const int M = 1e5 + 3;
    // {multiset size, multiset sum}.
    vector<vector<int>> dp(N + 1, vector<int>(N + 1));
    dp[1][1] = 1;
    for (int i = 2; i <= N; ++i)
    {
        for (int j = i; j; --j)
        {
            dp[i][j] = (dp[i - 1][j - 1] + (2 * j <= N ? dp[i][2 * j] : 0)) % M;
        }
    }
    cout << dp[N][1];
}
