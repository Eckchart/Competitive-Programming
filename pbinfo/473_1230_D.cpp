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
int n;
vector<vector<int>> dp, mat;


void update(const int idx, const int cur_line, const int excluded_pos)
{
    static int mask = 0, cur_nr_chosen{};
    
    if (cur_nr_chosen == cur_line)
    {
        dp[cur_line][mask | (1 << excluded_pos)] = max(dp[cur_line][mask | (1 << excluded_pos)], dp[cur_line - 1][mask] + mat[cur_line][excluded_pos]);
        
        return;
    }

    for (int j = idx; j < n; ++j)
    {
        if (j == excluded_pos)
        {
            continue;
        }

        mask |= 1 << j;
        ++cur_nr_chosen;
        update(j + 1, cur_line, excluded_pos);
        mask &= ~(1 << j);
        --cur_nr_chosen;
    }
}


int main()
{
    ifstream cin("teamwork.in");
    ofstream cout("teamwork.out");

    cin >> n;

    mat.resize(n, vector<int>(n));
    for (auto &line : mat)
    {
        for (auto &nr : line)
        {
            cin >> nr;
        }
    }

    dp.resize(n, vector<int>(1 << n));
    for (int i = 0; i < n; ++i)
    {
        dp[0][1 << i] = mat[0][i];
    }
    for (int i = 1; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            update(0, i, j);
        }
    }

    cout << dp[n - 1][(1 << n) - 1];
}


// Here's the solution with the iterate-through-all-2^n-subsets algorithm:

/*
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
    ifstream cin("teamwork.in");
    ofstream cout("teamwork.out");

    int n;
    cin >> n;

    vector<vector<int>> mat(n, vector<int>(n));
    for (auto &line : mat)
    {
        for (auto &nr : line)
        {
            cin >> nr;
        }
    }

    vector<vector<int>> dp(n, vector<int>(1 << n));
    for (int i = 0; i < n; ++i)
    {
        dp[0][1 << i] = mat[0][i];
    }
    for (int i = 1; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            for (int mask = 1; mask < (1 << n); ++mask)
            {
                if ((mask & (1 << j)) == 0 || __builtin_popcount(mask) != i + 1)
                {
                    continue;
                }

                // Note: for clearing (setting to 0) the bit at position 'j' (from right-to-left
                // and indexed from 0) for number 'mask', we can also just do the much simpler
                // and intuitive and easier to see 'mask - (1 << j)', *BUT* this works *IFF*
                // the bit at position 'j' is equal to 1, otherwise it does something else;
                // in this case, it actually *does* work to replace 'mask & ~(1 << j)' by
                // 'mask - (1 << j)' because we make sure above that the bit at position 'j'
                // is (set to) 1.
                dp[i][mask] = max(dp[i][mask], dp[i - 1][mask & ~(1 << j)] + mat[i][j]);
            }
        }
    }

    cout << dp[n - 1][(1 << n) - 1];
}
*/
