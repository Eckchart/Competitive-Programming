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
ifstream cin("blis.in");
ofstream cout("blis.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int K;
    string seq;
    cin >> K >> seq;
    const int INF = 2.1e9, len = seq.size();
    vector<int> dp(len + 1, INF);
    vector<vector<pi>> to_upd(len);
    dp[0] = -INF;

    auto bs = [&](const int cur_nr, vector<int> &vec) -> int
    {
        int left = 0, right = len, mid, ans;
        while (left <= right)
        {
            mid = (left + right) / 2;
            if (vec[mid] > cur_nr)
            {
                ans = mid;
                right = mid - 1;
            }
            else
            {
                left = mid + 1;
            }
        }
        return ans;
    };
    
    int ans1{}, ans2{};
    for (int i = 0; i < len; ++i)
    {
        for (int j = 0, cur_nr{}; j + i < len && j < K; ++j)
        {
            cur_nr = cur_nr << 1 | seq[i + j] - '0';
            ans1 = max(ans1, cur_nr);
            const int opt_upd_len = bs(cur_nr, dp);
            if (dp[opt_upd_len - 1] < cur_nr && cur_nr < dp[opt_upd_len])
            {
                to_upd[i + j].emplace_back(cur_nr, opt_upd_len);
            }
        }
        // We're basically making an update for 'i - 1' here, in a way...
        for (const auto &cur_upd : to_upd[i])
        {
            int upd_nr, upd_len;
            tie(upd_nr, upd_len) = cur_upd;
            if (dp[upd_len - 1] < upd_nr && upd_nr < dp[upd_len])
            {
                dp[upd_len] = upd_nr;
                ans2 = max(ans2, upd_len);
            }
        }
    }
    cout << ans1 << "\n" << ans2;
}
