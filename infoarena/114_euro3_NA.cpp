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
ifstream cin("euro3.in");
ofstream cout("euro3.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int N, Vmax;
        cin >> N >> Vmax;
        vector<int> nrs(N + 1);
        for (int i = 1; i <= N; ++i)
        {
            cin >> nrs[i];
        }
        sort(begin(nrs), end(nrs));
        // dp[i][j] = maximum (minimum) number of a subset of sum j formed from the first i elements of the given array
        // (after the given array has been sorted, that is).
        // reduced to a 2 x (Vmax + 1) matrix to reduce memory consumption.
        vector<vector<int>> dp(2, vector<int>(Vmax + 1));
        static const int INF = 2e9;
        vector<int> anss(Vmax + 1, INF);
        for (int i = 1; i <= N; ++i) 
        {
            dp[i & 1][nrs[i]] = nrs[i];
            for (int sum = 1; sum <= Vmax; ++sum)
            {
                // don't take
                dp[i & 1][sum] = max(dp[i & 1][sum], dp[(i - 1) & 1][sum]);
                
                // take (if pos)
                if (nrs[i] <= sum)
                {
                    dp[i & 1][sum] = max(dp[i & 1][sum], dp[(i - 1) & 1][sum - nrs[i]]);
                }

                // upd cur ans with cur opt dif
                if (dp[i & 1][sum])
                {
                    anss[sum] = min(anss[sum], nrs[i] - dp[i & 1][sum]);
                }
            }
        }
        for (int sum = 1; sum <= Vmax; ++sum)
        {
            if (anss[sum] == INF)
            {
                cout << "-1 ";
                continue;
            }
            cout << anss[sum] << " ";
        }
        cout << "\n";
    }
}

// for all x in range [1, Vmax], find a subset of sum x, s.t. the difference between its min elem and max elem is minimal,
// and output this difference.
