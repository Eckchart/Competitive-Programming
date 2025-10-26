#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll A, B;
    cin >> A >> B;
    
    auto is_prime = [](const int nr) -> bool
    {
        if (nr == 2 || nr == 3)
        {
            return true;
        }
        if (nr % 2 == 0 || nr % 3 == 0 || nr < 2)
        {
            return false;
        }
        for (int cand = 5; cand * cand <= nr; cand += 6)
        {
            if (nr % cand == 0 || nr % (cand + 2) == 0)
            {
                return false;
            }
        }
        return true;
    };
    
    auto solve = [&is_prime](const string &nr) -> ll
    {
        const int NR_DIGS = nr.size(), MAX_DIG_SUM = 9 * NR_DIGS;
        vector<vector<vector<ll>>> dp(NR_DIGS + 1, vector<vector<ll>>(MAX_DIG_SUM + 1, vector<ll>(2)));
        dp[NR_DIGS][0][0] = dp[NR_DIGS][0][1] = 1;
        for (int suf_pos = NR_DIGS - 1; ~suf_pos; --suf_pos)
        {
            for (int dig_sum = 0; dig_sum <= MAX_DIG_SUM; ++dig_sum)
            {
                for (int dig = 0; dig <= min(9, dig_sum); ++dig)
                {
                    dp[suf_pos][dig_sum][0] += dp[suf_pos + 1][dig_sum - dig][0];
                }
                for (int dig = 0; dig <= min(nr[suf_pos] - '0', dig_sum); ++dig)
                {
                    dp[suf_pos][dig_sum][1] += dp[suf_pos + 1][dig_sum - dig][dig == nr[suf_pos] - '0'];
                }
            }
        }

        ll res{};
        for (int dig_sum = 2; dig_sum <= MAX_DIG_SUM; ++dig_sum)
        {
            res += dp[0][dig_sum][1] * is_prime(dig_sum);
        }
        return res;
    };

    cout << solve(to_string(B)) - solve(to_string(A - 1));
}


// Could we also do the dp from beginning to end (i.e. as a prefix dp), instead of
// from end to beginning (i.e. as a suffix dp)? it would seem so, but i have to look
// into it a bit Deeper..
