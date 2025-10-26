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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin >> T;

    while (T--)
    {
        ll L, R;
        cin >> L >> R;
        
        // Better than not using 'static' ig, since the lambda only gets initialised, or whatever, once??
        // (eh, doesn't seem to be, see difference between '110569861' and '110569932').
        static auto solve = [](const string &nr) -> ll
        {
            static const int MAX_ATMOST_NONZERO_DIGS = 3;
            const int NR_DIGS = nr.size();
            vector<vector<vector<ll>>> dp(NR_DIGS + 1, vector<vector<ll>>(MAX_ATMOST_NONZERO_DIGS + 1, vector<ll>(2)));
            for (int atmost_nr_nonzero_digs = 0; atmost_nr_nonzero_digs <= MAX_ATMOST_NONZERO_DIGS; ++atmost_nr_nonzero_digs)
            {
                dp[NR_DIGS][atmost_nr_nonzero_digs][0] = dp[NR_DIGS][atmost_nr_nonzero_digs][1] = 1;
            }
            for (int suf_pos = NR_DIGS - 1; ~suf_pos; --suf_pos)
            {
                for (int cur_atmost_nonzero_digs = 0; cur_atmost_nonzero_digs <= MAX_ATMOST_NONZERO_DIGS; ++cur_atmost_nonzero_digs)
                {
                    // Not tight:
                    if (cur_atmost_nonzero_digs == 0)
                    {
                        dp[suf_pos][cur_atmost_nonzero_digs][0] += dp[suf_pos + 1][cur_atmost_nonzero_digs][0];
                    }
                    else
                    {
                        //                                                       |prepend 0|                                     |prepend 1...9|
                        dp[suf_pos][cur_atmost_nonzero_digs][0] += dp[suf_pos + 1][cur_atmost_nonzero_digs][0] + 9 * dp[suf_pos + 1][cur_atmost_nonzero_digs - 1][0];
                    }

                    // Tight:
                    if (cur_atmost_nonzero_digs == 0)
                    {
                        // It quite obviously *doesn't* matter if it's 'dp[suf_pos + 1][cur_atmost_nonzero_digs][1]' or
                        // 'dp[suf_pos + 1][cur_atmost_nonzero_digs][0]'.
                        dp[suf_pos][cur_atmost_nonzero_digs][1] += dp[suf_pos + 1][cur_atmost_nonzero_digs][1];
                    }
                    else
                    {
                        const int cur_dig = nr[suf_pos] - '0';
                        if (cur_dig == 0)
                        {
                            //                                                   |prepend 0|
                            dp[suf_pos][cur_atmost_nonzero_digs][1] += dp[suf_pos + 1][cur_atmost_nonzero_digs][1];
                        }
                        else
                        {
                            //                                                   |prepend 0|
                            dp[suf_pos][cur_atmost_nonzero_digs][1] += dp[suf_pos + 1][cur_atmost_nonzero_digs][0];
                            //                                                                  |prepend 1...cur_dig - 1|
                            dp[suf_pos][cur_atmost_nonzero_digs][1] += (cur_dig - 1) * dp[suf_pos + 1][cur_atmost_nonzero_digs - 1][0];
                            //                                                  |prepend cur_dig|
                            dp[suf_pos][cur_atmost_nonzero_digs][1] += dp[suf_pos + 1][cur_atmost_nonzero_digs - 1][1];
                        }
                    }
                }
            }

            return dp[0][3][1];
        };

        cout << solve(to_string(R)) - solve(to_string(L - 1)) << "\n";
    }
}

