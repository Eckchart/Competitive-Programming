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
ifstream cin("partii.in");
ofstream cout("partii.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, M;
    cin >> N >> M;
    vector<vector<int>> A(N, vector<int>(M));
    for (auto &row : A)
    {
        for (auto &nr : row)
        {
            cin >> nr;
        }
    }
    enum { du, lr, ud, rl };
    vector<vector<int>> dp[4];
    for (int i = 0; i < 4; ++i)
    {
        dp[i].resize(N, vector<int>(M, 1));
    }
    // down-up
    for (int j = 0; j < M; ++j)
    {
        for (int i = 0; i + 1 < N; ++i)
        {
            if (A[i + 1][j] > A[i][j])
            {
                dp[du][i + 1][j] += dp[du][i][j];
            }
        }
    }
    // left-right
    for (int i = 0; i < N; ++i)
    {
        for (int j = M - 1; j; --j)
        {
            if (A[i][j - 1] > A[i][j])
            {
                dp[lr][i][j - 1] += dp[lr][i][j];
            }
        }
    }
    // up-down
    for (int j = 0; j < M; ++j)
    {
        for (int i = N - 1; i; --i)
        {
            if (A[i - 1][j] > A[i][j])
            {
                dp[ud][i - 1][j] += dp[ud][i][j];
            }
        }
    }
    // right-left
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j + 1 < M; ++j)
        {
            if (A[i][j + 1] > A[i][j])
            {
                dp[rl][i][j + 1] += dp[rl][i][j];
            }
        }
    }
    int ans{};
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            ans = max(ans, dp[du][i][j] + dp[lr][i][j] + dp[ud][i][j] + dp[rl][i][j] - 3);
        }
    }
    cout << ans;
}
