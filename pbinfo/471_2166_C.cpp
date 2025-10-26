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
const int M = 9973;


int main()
{
    ifstream cin("numere19.in");
    ofstream cout("numere19.out");

    int a, b;
    cin >> a >> b;

    auto mod = [&](const int a) -> int
    {
        return a % M;
    };
    
    // If the current number to add a divisor to ('j') *isn't* 'b' and
    // if the current divisor to add is strictly greater than 9 (has strictly
    // more than 1 digit), we do not add it, because if the number is not 'b',
    // we don't need its divisors beyond 9.
    vector<vector<int>> divisors(b + 1);
    for (int i = 1; i <= 9; ++i)
    {
        for (int j = i; j < b; j += i)
        {
            divisors[j].emplace_back(i);
        }
    }
    for (int i = 1; i * i <= b; ++i)
    {
        if (b % i == 0)
        {
            divisors[b].emplace_back(i);
            if (i * i != b)
            {
                divisors[b].emplace_back(b / i);
            }
        }
    }
    sort(begin(divisors[b]), end(divisors[b]));  // So much for some cute little optimisation(s) ;d

    // dp[i][j] - nr. of numbers having 'i' digits, such that the product of the digits of any chosen number is 'j';
    // our vector only contains 2 lines because otherwise we'd get MLE (we can do this because we only need the last line
    // for the recurrence).
    vector<vector<int>> dp(2, vector<int>(b + 1));
    for (int digs_prod = 1; digs_prod <= 9; ++digs_prod)
    {
        dp[1][digs_prod] = 1;
    }
    bool cur_line{};
    for (int nr_digs = 2; nr_digs <= a; ++nr_digs, cur_line ^= 1)
    {
        for (const int digs_prod : divisors[b])
        {
            int cur_val{};
            for (const int cur_divisor : divisors[digs_prod])
            {
                // Still possible to happen (when 'digs_prod' = 'b')!
                if (cur_divisor > 9)
                {
                    break;
                }

                cur_val = mod(cur_val + dp[1 ^ cur_line][digs_prod / cur_divisor]);
            }
            dp[cur_line][digs_prod] = cur_val;
        }
    }

    cout << dp[a & 1][b];
}


// I don't think this is possible to do with memoisation btw (at least, if you want the
// memoisation array to only have 2 lines..)...
