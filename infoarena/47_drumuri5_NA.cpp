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
int N, M, cur_SCC_idx;
vector<vector<int>> init_graph, transpose_graph, condensation_graph;
vector<int> top_order, SCC_idxs, in_deg, max_path_len;
vector<bool> was_visited, is_popular_SCC;


void dfs1(const int vertex)
{
    was_visited[vertex] = true;

    for (const int adj_vertex : init_graph[vertex])
    {
        if (!was_visited[adj_vertex])
        {
            dfs1(adj_vertex);
        }
    }
    top_order.emplace_back(vertex);
}


void dfs2(const int vertex)
{
    was_visited[vertex] = true;
    SCC_idxs[vertex] = cur_SCC_idx;

    for (const int adj_vertex : transpose_graph[vertex])
    {
        if (!was_visited[adj_vertex])
        {
            dfs2(adj_vertex);
        }
    }
}


void Kosaraju()
{
    was_visited.resize(N + 1);
    for (int node = 1; node <= N; ++node)
    {
        if (!was_visited[node])
        {
            dfs1(node);
        }
    }

    reverse(begin(top_order), end(top_order));
    SCC_idxs.resize(N + 1), was_visited.assign(N + 1, 0);
    for (const int node : top_order)
    {
        if (!was_visited[node])
        {
            ++cur_SCC_idx;
            dfs2(node);
        }
    }
    was_visited.assign(N + 1, 0);  // Reset for 'max_path_dfs()' function.
}


void build_condensation_graph()
{
    condensation_graph.resize(cur_SCC_idx + 1), in_deg.resize(cur_SCC_idx + 1), max_path_len.resize(cur_SCC_idx + 1);
    for (int node = 1; node <= N; ++node)
    {
        for (const int adj_node : init_graph[node])
        {
            if (SCC_idxs[node] != SCC_idxs[adj_node])
            {
                condensation_graph[SCC_idxs[node]].emplace_back(SCC_idxs[adj_node]);
                ++in_deg[SCC_idxs[adj_node]];
            }
        }
    }
}


int max_path_dfs(const int vertex)
{
    was_visited[vertex] = true;

    for (const int adj_vertex : condensation_graph[vertex])
    {
        if (!was_visited[adj_vertex])
        {
            max_path_len[vertex] = max(max_path_len[vertex], 1 + max_path_dfs(adj_vertex));
        }
        else
        {
            max_path_len[vertex] = max(max_path_len[vertex], 1 + max_path_len[adj_vertex]);
        }
    }
    return max_path_len[vertex];
}


// You may also do the 'Kahn()' function like this:
/*
void Kahn()
{
    vector<vector<int>> in0_nodes(N);
    int cur_max_path_len{}, nr_in0_nodes{};
    for (int node = 1; node <= cur_SCC_idx; ++node)
    {
        if (in_deg[node] == 0)
        {
            max_path_dfs(node);
            in0_nodes[max_path_len[node]].emplace_back(node);
            ++nr_in0_nodes;
            cur_max_path_len = max(cur_max_path_len, max_path_len[node]);
        }
    }

    is_popular_SCC.resize(cur_SCC_idx + 1);
    while (~cur_max_path_len)
    {
        if (nr_in0_nodes == 1)
        {
            is_popular_SCC[in0_nodes[cur_max_path_len].front()] = true;
        }

        for ( ; !in0_nodes[cur_max_path_len].empty(); in0_nodes[cur_max_path_len].pop_back(), --nr_in0_nodes)
        {
            const int max_path_node = in0_nodes[cur_max_path_len].back();
            for (const int adj_max_path_node : condensation_graph[max_path_node])
            {
                if (--in_deg[adj_max_path_node] == 0)
                {
                    in0_nodes[max_path_len[adj_max_path_node]].emplace_back(adj_max_path_node);
                    ++nr_in0_nodes;
                }
            }
        }

        for ( ; ~cur_max_path_len && in0_nodes[cur_max_path_len].empty(); --cur_max_path_len)
            ;
    }
}
*/


void Kahn()
{
    struct comp
    {
        inline bool operator()(const int node1, const int node2)
        {
            return max_path_len[node1] < max_path_len[node2];
        }
    };
    
    priority_queue<int, vector<int>, comp> in0_nodes;
    int nr_in0_nodes{};
    for (int node = 1; node <= cur_SCC_idx; ++node)
    {
        if (in_deg[node] == 0)
        {
            max_path_dfs(node);
            in0_nodes.emplace(node);
            ++nr_in0_nodes;
        }
    }

    // Need 'cur_max_path_len' to *NOT* be equal to 'max_path_len[in0_nodes.top()]' the first time we enter the
    // 'while' block, because it may be the case that in the very initial (condensation) graph we may have only
    // *ONE* node with in-degree equal to 0, which means we'll have to mark it as popular as well.
    int cur_max_path_len = -1;
    is_popular_SCC.resize(cur_SCC_idx + 1);
    while (nr_in0_nodes)
    {
        const int cur_node = in0_nodes.top();
        if (max_path_len[cur_node] != cur_max_path_len)
        {
            cur_max_path_len = max_path_len[cur_node];
            if (nr_in0_nodes == 1)
            {
                is_popular_SCC[cur_node] = true;
            }
        }
        in0_nodes.pop();
        --nr_in0_nodes;

        for (const int adj_node : condensation_graph[cur_node])
        {
            if (--in_deg[adj_node] == 0)
            {
                in0_nodes.emplace(adj_node);
                ++nr_in0_nodes;
            }
        }
    }
}


int main()
{
    ifstream cin("drumuri5.in");
    ofstream cout("drumuri5.out");

    cin >> N >> M;

    init_graph.resize(N + 1), transpose_graph.resize(N + 1);
    while (M--)
    {
        int x, y;
        cin >> x >> y;

        init_graph[x].emplace_back(y);
        transpose_graph[y].emplace_back(x);
    }

    Kosaraju();
    build_condensation_graph();
    Kahn();

    vector<int> res;
    res.reserve(N);
    for (int node = 1; node <= N; ++node)
    {
        if (is_popular_SCC[SCC_idxs[node]])
        {
            res.emplace_back(node);
        }
    }

    cout << res.size() << "\n";
    for (const int popular_node : res)
    {
        cout << popular_node << " ";
    }
}
