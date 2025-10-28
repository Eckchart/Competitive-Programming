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
ifstream cin("biperm.in");
ofstream cout("biperm.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int n;
    cin >> n;
    vector<vector<int>> mat(2, vector<int>(n));
    vector<vector<int>> occ(2, vector<int>(n + 1));
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            int nr;
            cin >> nr;
            mat[i][j] = nr;
            ++occ[i][nr];
        }
    }
    // {anode, column}.
    vector<vector<pi>> adj(n + 1), tadj(n + 1);
    for (int j = 0; j < n; ++j)
    {
        const int nr0 = mat[0][j], nr1 = mat[1][j];
        adj[nr0].emplace_back(nr1, j);
        tadj[nr1].emplace_back(nr0, j);
    }
    vector<bool> was_vis(n + 1);
    int nr_swaps, nr_nodes_in_cur_cc;

    auto min_dfs = [&](auto &self, const int node) -> void
    {
        ++nr_nodes_in_cur_cc;
        was_vis[node] = true;
        for (const auto &anode : adj[node])
        {
            if (!was_vis[anode.first])
            {
                self(self, anode.first);
            }
        }
        for (const auto &tanode : tadj[node])
        {
            if (!was_vis[tanode.first])
            {
                ++nr_swaps;
                swap(mat[0][tanode.second], mat[1][tanode.second]);
                self(self, tanode.first);
            }
        }
    };

    int min_nr_moves{}, nr_distinct_biperms{1};
    for (int col = 0; col < n; ++col)
    {
        const int nr0 = mat[0][col], nr1 = mat[1][col];
        if (!was_vis[nr0])
        {
            nr_swaps = nr_nodes_in_cur_cc = 0;
            if (occ[0][nr0] == 2)
            {
                int other_nr, other_col;
                tie(other_nr, other_col) = adj[nr0].back();
                adj[nr0].pop_back();
                tadj[other_nr].emplace_back(nr0, other_col);
                swap(mat[0][other_col], mat[1][other_col]);
                nr_swaps = 1;
            }
            min_dfs(min_dfs, nr0);
            if (nr0 ^ nr1)
            {
                nr_distinct_biperms *= 2;
            }
            // For this graph, the number of (directed) edges in a connected component
            // will always be equal to the connected component's number of nodes.
            min_nr_moves += min(nr_swaps, nr_nodes_in_cur_cc - nr_swaps);
        }
    }
    cout << nr_distinct_biperms << " " << min_nr_moves << "\n";
    for (const auto &row : mat)
    {
        for (const int nr : row)
        {
            cout << nr << " \n"[nr == row.back()];
        }
    }
}
