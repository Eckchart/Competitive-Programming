#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
vector<vector<int>> adj, tadj, SCCs, SCCs_adj;
vector<int> top_sort, SCCs_idxs, SCCs_in_deg;
vector<bool> was_visited, is_loop;
int cur_SCC_idx;


void dfs1(const int node)
{
    was_visited[node] = true;
    for (const int adj_node : adj[node])
    {
        if (!was_visited[adj_node])
        {
            dfs1(adj_node);
        }
    }
    top_sort.emplace_back(node);
}


void dfs2(const int node)
{
    was_visited[node] = true;
    SCCs_idxs[node] = cur_SCC_idx;
    for (const int adj_node : tadj[node])
    {
        if (!was_visited[adj_node])
        {
            dfs2(adj_node);
        }
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, m;
        cin >> n >> m;

        is_loop.assign(n + 1), adj.assign(n + 1), tadj.assign(n + 1);
        while (m--)
        {
            int a, b;
            cin >> a >> b;

            if (a == b)
            {
                is_loop[a] = true;
            }
            adj[a].emplace_back(b);
            tadj[b].emplace_back(a);
        }

        auto Kosaraju = [&]() -> pair<vector<vector<int>>, int>
        {
            was_visited.assign(n + 1);
            top_sort.reserve(n);
            for (int node = 1; node <= n; ++node)
            {
                if (!was_visited[node])
                {
                    dfs1(node);
                }
            }

            SCCs_idxs.assign(n + 1, 0), was_visited.assign(n + 1);
            cur_SCC_idx = 0;
            while (!top_sort.empty())
            {
                const int node = top_sort.back();
                top_sort.pop_back();
                if (!was_visited[node])
                {
                    ++cur_SCC_idx;
                    dfs2(node);
                }
            }

            SCCs_in_deg.assign(cur_SCC_idx + 1, 0), SCCs_adj.assign(cur_SCC_idx + 1), SCCs.assign(cur_SCC_idx + 1);
            for (int node = 1; node <= n; ++node)
            {
                SCCs[SCCs_idxs[node]].emplace_back(node);
                for (const int adj_node : adj[node])
                {
                    if (SCCs_idxs[node] ^ SCCs_idxs[adj_node])
                    {
                        SCCs_adj[SCCs_idxs[node]].emplace_back(SCCs_idxs[adj_node]);
                        ++SCCs_in_deg[SCCs_idxs[adj_node]];
                    }
                }
            }
            return {SCCs_adj, cur_SCC_idx};
        };

        int nr_SCCs;
        tie(SCCs_adj, nr_SCCs) = move(Kosaraju());
        // nr_paths[i] = nr. paths from SCC of node 1 to SCC with idx = i.
        vector<int> nr_paths(nr_SCCs + 1);

        auto Kahn = [&]() -> void
        {
            queue<int> in0_nodes;
            for (int cur_SCC_idx = 1; cur_SCC_idx <= nr_SCCs; ++cur_SCC_idx)
            {
                if (SCCs_in_deg[cur_SCC_idx] == 0 && cur_SCC_idx != SCCs_idxs[1])
                {
                    in0_nodes.emplace(cur_SCC_idx);
                }
            }

            while (!in0_nodes.empty())
            {
                const int cur_node = in0_nodes.front();
                in0_nodes.pop();
                for (const int adj_node : SCCs_adj[cur_node])
                {
                    if (--SCCs_in_deg[adj_node] == 0 && adj_node != SCCs_idxs[1])
                    {
                        in0_nodes.emplace(adj_node);
                    }
                }
            }

            assert(SCCs_in_deg[SCCs_idxs[1]] == 0);
            in0_nodes.emplace(SCCs_idxs[1]);
            nr_paths[SCCs_idxs[1]] = SCCs[SCCs_idxs[1]].front() != SCCs[SCCs_idxs[1]].back() || is_loop[1] ? 1e9 : 1;
            while (!in0_nodes.empty())
            {
                const int cur_node = in0_nodes.front();
                in0_nodes.pop();
                for (const int adj_node : SCCs_adj[cur_node])
                {
                    if (--SCCs_in_deg[adj_node] == 0)
                    {
                        in0_nodes.emplace(adj_node);
                    }
                    if (nr_paths[adj_node] == 1e9)
                    {
                        continue;
                    }
                    if (SCCs[adj_node].front() != SCCs[adj_node].back() || is_loop[SCCs[adj_node].front()] || nr_paths[cur_node] == 1e9)
                    {
                        nr_paths[adj_node] = 1e9;
                    }
                    else
                    {
                        nr_paths[adj_node] = min(2, nr_paths[adj_node] + nr_paths[cur_node]);
                    }
                }
            }
        };

        Kahn();
        vector<int> res(n + 1);
        for (int cur_SCC_idx = 1; cur_SCC_idx <= nr_SCCs; ++cur_SCC_idx)
        {
            for (const int node : SCCs[cur_SCC_idx])
            {
                if (nr_paths[cur_SCC_idx] == 1e9)
                {
                    res[node] = -1;
                }
                else
                {
                    res[node] = nr_paths[cur_SCC_idx];
                }
            }
        }

        for (int node = 1; node <= n; ++node)
        {
            cout << res[node] << " ";
        }
        cout << "\n";
    }
}
