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
ifstream cin("antivirus.in");
ofstream cout("antivirus.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int N, K;
        cin >> N >> K;
        vector<int> nrs(N);
        for (auto &nr : nrs)
        {
            cin >> nr;
        }
        vector<int> last0(N, -1);
        int cur_last0_pos = -1;
        for (int i = 0; i < N; ++i)
        {
            last0[i] = cur_last0_pos;
            if (nrs[i] == 0)
            {
                cur_last0_pos = i;
            }
        }
        vector<int> pref(N);
        partial_sum(begin(nrs), end(nrs), begin(pref));
        static const int INF = 2.1e9;
        vector<vector<int>> dp(N, vector<int>(K + 1, INF));
        dp[0][!nrs.front()] = 0;
        for (int i = 1, pref0 = nrs.front() == 0; i < N; ++i)
        {
            dp[i][pref0 += nrs[i] == 0] = 0;
            for (int j = pref0 + 1; j <= K; ++j)
            {
                dp[i][j] = dp[i - 1][j];
                if (nrs[i] == 0)
                {
                    const int ub = min(j - 1, i - last0[i] - 1);
                    for (int k = 0; k <= ub; ++k)
                    {
                        if (i - k - 1 == -1)
                        {
                            if (j == i + 1)
                            {
                                dp[i][j] = min(dp[i][j], pref[i]);
                            }
                        }
                        else if (dp[i - k - 1][j - 1 - k] ^ INF)
                        {
                            dp[i][j] = min(dp[i][j], pref[i] - (i - k - 1 >= 0 ? pref[i - k - 1] : 0) + dp[i - k - 1][j - 1 - k]);
                        }
                    }
                }
                else
                {
                    if (last0[i] == -1)
                    {
                        continue;
                    }
                    if (j - (i - last0[i]) >= 0 && dp[last0[i]][j - (i - last0[i])] ^ INF)
                    {
                        dp[i][j] = min(dp[i][j], dp[last0[i]][j - (i - last0[i])] + pref[i] - pref[last0[i]]);
                    }
                }
            }
        }
        cout << dp[N - 1][K] << "\n";
    }
}
