#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// adj1 - only edges with weight = 0;
vector<vector<int>> adj1;
// adj2 - all edges.
vector<vector<pi>> adj2;
vector<bool> was_visited;
vector<int> CC_node;


void dfs(const int node, const int cur_CC)
{
    was_visited[node] = true;
    CC_node[node] = cur_CC;

    for (const int adj_node : adj1[node])
    {
        if (!was_visited[adj_node])
        {
            dfs(adj_node, cur_CC);
        }
    }
}


void set_CCs(const int n)
{
    for (int node = 1, CC = 0; node <= n; ++node)
    {
        if (!was_visited[node])
        {
            dfs(node, CC++);
        }
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n, m, k;
    cin >> n >> m >> k;

    vector<int> type_of(n + 1);
    for (int cur_type = 1; cur_type <= k; ++cur_type)
    {
        int cnt_cur_type;
        cin >> cnt_cur_type;

        static int cur_node{1};
        for (int j = 0; j < cnt_cur_type; ++j)
        {
            type_of[cur_node++] = cur_type;
        }
    }
    adj1.resize(n + 1), adj2.resize(n + 1);
    vector<vector<pi>> adj3(k + 1);  // condensed graph.
    while (m--)
    {
        int u, v, x;
        cin >> u >> v >> x;

        adj2[u].emplace_back(v, x);
        adj2[v].emplace_back(u, x);
        if (type_of[u] != type_of[v])
        {
            adj3[type_of[u]].emplace_back(type_of[v], x);
            adj3[type_of[v]].emplace_back(type_of[u], x);
        }
        if (x == 0)
        {
            adj1[u].emplace_back(v);
            adj1[v].emplace_back(u);
        }
    }

    was_visited.resize(n + 1), CC_node.resize(n + 1);
    set_CCs(n);
    for (int node = 1; node + 1 <= n; ++node)
    {
        bool cond{true};
        for ( ; node + 1 <= n && type_of[node] == type_of[node + 1] && cond; ++node)
        {
            cond &= CC_node[node] == CC_node[node + 1];
        }
        if (!cond)
        {
            cout << "No";
            return 0;
        }
    }
    cout << "Yes\n";

    // '1e9' is fine as INF.
    vector<vector<int>> shortest_dist(k + 1, vector<int>(k + 1, 1e9));
    auto Dijkstra = [&](const int start_node, vector<int> &shortest_dist) -> void
    {
        shortest_dist[start_node] = 0;
        priority_queue<pi, vector<pi>, greater<pi>> unmarked_nodes;
        unmarked_nodes.emplace(shortest_dist[start_node], start_node);

        while (!unmarked_nodes.empty())
        {
            const int node = unmarked_nodes.top().second, dist_from_start_node = unmarked_nodes.top().first;
            unmarked_nodes.pop();
            if (dist_from_start_node != shortest_dist[node])
            {
                continue;
            }

            for (const auto &edge : adj3[node])
            {
                const int adj_node = edge.first, weight = edge.second;
                if (dist_from_start_node + weight < shortest_dist[adj_node])
                {
                    shortest_dist[adj_node] = dist_from_start_node + weight;
                    unmarked_nodes.emplace(shortest_dist[adj_node], adj_node);
                }
            }
        }
    };

    for (int type = 1; type <= k; ++type)
    {
        Dijkstra(type, shortest_dist[type]);
    }

    for (int type1 = 1; type1 <= k; ++type1)
    {
        for (int type2 = 1; type2 <= k; ++type2)
        {
            cout << (shortest_dist[type1][type2] == 1e9 ? -1 : shortest_dist[type1][type2]) << " \n"[type2 == k];
        }
    }
}


// Perhaps this Dijkstra variant could be / have been hacked, since it seems the complexity
// of the Dijkstra (which I'm pretty sure dominates the other complexities) is O((k + m) * log2(m) * k) =
// = 834634433.8404498 for k = 500 and m = 10^5, and I reckon you *can* actually have 10^5 edges even in
// the condensed graph, by e.g. having a multigraph with 10^5 edges between 2 nodes of *unequal* type,
// though this seems quite easy to solve, either by just using Roy-Floyd, or by just having only one edge
// between any two nodes: the one with the minimum cost of all the given ones.
// Roy-Floyd variant: https://codeforces.com/contest/400/submission/117926766.
