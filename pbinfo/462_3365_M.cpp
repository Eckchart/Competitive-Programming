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
int nr_SCCs, cur_SCC_idx;
vector<vector<int>> adj, t_adj;
vector<int> top_order, SCC_idxs;
vector<bool> was_visited;


void dfs1(const int vertex)
{
    was_visited[vertex] = true;

    for (const int adj_vertex : adj[vertex])
    {
        if (!was_visited[adj_vertex])
        {
            dfs1(adj_vertex);
        }
    }
    top_order.emplace_back(vertex);
}


void dfs2(const int vertex, vector<int> &cur_SCC)
{
    was_visited[vertex] = true;
    cur_SCC.emplace_back(vertex);

    for (const int adj_vertex : t_adj[vertex])
    {
        if (!was_visited[adj_vertex])
        {
            dfs2(adj_vertex, cur_SCC);
        }
    }
}


void Kosaraju(const int nr_nodes)
{
    for (int node = 1; node <= nr_nodes; ++node)
    {
        if (!was_visited[node])
        {
            dfs1(node);
        }
    }

    reverse(begin(top_order), end(top_order));
    was_visited.assign(nr_nodes + 1, 0);
    vector<vector<int>> SCCs;
    SCCs.reserve(nr_nodes);
    for (const int node : top_order)
    {
        if (!was_visited[node])
        {
            vector<int> cur_SCC;
            dfs2(node, cur_SCC);
            // We actually don't need to sort 'cur_SCC' here, basically because of the fact
            // that we'll always begin (to construct) an SCC with the lowest possible node
            // index, because when we are getting the topological ordering, we are going
            // with 'node' from 1 to 'nr_nodes', and then if you work it out a bit, you'll
            // see it's all fine and correct, but *definitely* non-trivial!
            SCCs.emplace_back(cur_SCC);
        }
    }
    sort(begin(SCCs), end(SCCs), [](const vector<int> &SCC1, const vector<int> &SCC2)
    {
        return SCC1.front() < SCC2.front();
    });

    for (const auto &SCC : SCCs)
    {
        ++cur_SCC_idx;
        for (const int node : SCC)
        {
            SCC_idxs[node] = cur_SCC_idx;
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    adj.resize(n + 1), t_adj.resize(n + 1), was_visited.resize(n + 1), SCC_idxs.resize(n + 1);
    while (m--)
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        t_adj[y].emplace_back(x);
    }

    Kosaraju(n);

    // cur_SCC_idx = nr. of SCCs.
    vector<vector<int>> condensation_graph(cur_SCC_idx + 1);
    for (int node = 1; node <= n; ++node)
    {
        for (const int adj_node : adj[node])
        {
            if (SCC_idxs[node] != SCC_idxs[adj_node])
            {
                condensation_graph[SCC_idxs[node]].emplace_back(SCC_idxs[adj_node]);
            }
        }
    }

    for (int SCC_idx = 1; SCC_idx <= cur_SCC_idx; ++SCC_idx)
    {
        sort(begin(condensation_graph[SCC_idx]), end(condensation_graph[SCC_idx]));
        for (const int adj_node : condensation_graph[SCC_idx])
        {
            cout << adj_node << " ";
        }
        if (condensation_graph[SCC_idx].empty())
        {
            cout << "0";
        }
        cout << "\n";
    }
}
