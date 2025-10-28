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
ifstream cin("iepuri2.in");
ofstream cout("iepuri2.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n, k;
    cin >> n >> k;
    vector<vector<int>> adj(n + 1);
    vector<int> parent(n + 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int x, y;
        cin >> x >> y;
        adj[x].emplace_back(y);
        parent[y] = x;
    }
    const int M = 30011;
    vector<vector<int>> dp(n + 1, vector<int>(k + 1, 1));
    // suf_dp[i][j] = sum{j <= q <= k}(dp[i][q]) % M.
    vector<vector<int>> suf_dp(n + 1, vector<int>(k + 1));

    auto dfs = [&](auto &self, const int vertex) -> void
    {
        if (adj[vertex].empty())  // leaf node (base case for the recursion, basically)
        {
            suf_dp[vertex][k] = 1;
            for (int cur_nr_carrots = k - 1; cur_nr_carrots; --cur_nr_carrots)
            {
                suf_dp[vertex][cur_nr_carrots] = dp[vertex][cur_nr_carrots] + suf_dp[vertex][cur_nr_carrots + 1];
                if (suf_dp[vertex][cur_nr_carrots] >= M)
                {
                    suf_dp[vertex][cur_nr_carrots] -= M;
                }
            }
        }
        for (const int desc_vertex : adj[vertex])
        {
            self(self, desc_vertex);
            for (int cur_nr_carrots = k - 1; cur_nr_carrots; --cur_nr_carrots)
            {
                dp[vertex][cur_nr_carrots] = (dp[vertex][cur_nr_carrots] * suf_dp[desc_vertex][cur_nr_carrots + 1]) % M;
                suf_dp[vertex][cur_nr_carrots] = dp[vertex][cur_nr_carrots] + suf_dp[vertex][cur_nr_carrots + 1];
                if (suf_dp[vertex][cur_nr_carrots] >= M)
                {
                    suf_dp[vertex][cur_nr_carrots] -= M;
                }
            }
        }
    };

    const int root = find(begin(parent) + 1, end(parent), 0) - begin(parent);
    dfs(dfs, root);
    cout << suf_dp[root][1];
}
