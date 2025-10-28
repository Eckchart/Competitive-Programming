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
ifstream cin("cezar.in");
ofstream cout("cezar.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, K;
    cin >> N >> K;
    vector<vector<int>> adj(N + 1);
    vector<int> deg(N + 1);
    for (int k = 0; k < N - 1; ++k)
    {
        int i, j;
        cin >> i >> j;
        adj[i].emplace_back(j);
        adj[j].emplace_back(i);
        ++deg[i], ++deg[j];
    }

    // The central vertex of the tree will represent the place where the senators will meet
    int central_vertex;
    queue<int> deg1_nodes;
    for (int node = 1; node <= N; ++node)
    {
        if (deg[node] == 1)
        {
            deg1_nodes.emplace(node);
        }
    }
    while (true)
    {
        const int cnode = deg1_nodes.front();
        deg1_nodes.pop();
        if (deg1_nodes.empty())
        {
            central_vertex = cnode;
            break;
        }
        for (const int anode : adj[cnode])
        {
            if (--deg[anode] == 1)
            {
                deg1_nodes.emplace(anode);
            }
        }
    }
    vector<int> st_size(N + 1, 1);

    auto dfs = [&](auto &self, const int cnode, const int parent, const int cur_path_len) -> pi
    {
        // After the 'for' block, this will represent the sum of the distances of all
        // the nodes of the subtree rooted at 'cnode' to the current root of the tree.
        int sum_path_lens{cur_path_len};
        for (const int anode : adj[cnode])
        {
            if (anode ^ parent)
            {
                const auto aux = self(self, anode, cnode, cur_path_len + 1);
                st_size[cnode] += aux.first;
                sum_path_lens += aux.second;
            }
        }
        return {st_size[cnode], sum_path_lens};
    };

    const int sum_all_dists = dfs(dfs, central_vertex, -1, 0).second;
    sort(st_size.rbegin(), st_size.rend());
    cout << sum_all_dists - accumulate(begin(st_size) + 1, begin(st_size) + 1 + K, 0);
}

// O((N) + (N + M)) = O((N) + (N - 1)) = O(N) time complexity :O (whereas the editorial's is like O(N * log(N)) ;p)
