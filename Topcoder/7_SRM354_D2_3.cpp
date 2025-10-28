#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


class UnsealTheSafe
{
public:
    ll countPasswords(int N)
    {
        vector<int> adj[10];
        adj[0] = {7};
        adj[1] = {2, 4};
        adj[2] = {1, 3, 5};
        adj[3] = {2, 6};
        adj[4] = {1, 5, 7};
        adj[5] = {2, 4, 6, 8};
        adj[6] = {3, 5, 9};
        adj[7] = {4, 8, 0};
        adj[8] = {5, 7, 9};
        adj[9] = {6, 8};

        vector<vector<ll>> dp(N + 1, vector<ll>(10));
        fill(begin(dp[1]), end(dp[1]), 1);
        for (int cur_nr_digs = 2; cur_nr_digs <= N; ++cur_nr_digs)
        {
            for (int cur_dig = 0; cur_dig <= 9; ++cur_dig)  // calculate dp[n][d], 2 <= n <= N, 0 <= d <= 9.
            {
                for (const int pos_last_dig : adj[cur_dig])  // possible_last_digit
                {
                    dp[cur_nr_digs][cur_dig] += dp[cur_nr_digs - 1][pos_last_dig];
                }
            }
        }

        return accumulate(begin(dp[N]), end(dp[N]), 0ll);
    }
};
