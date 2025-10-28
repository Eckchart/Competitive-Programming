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
const int MAX_NODE_IDX = 1e5;
int N, M;  // N - given nr. of nodes, M - given nr. of edges.
// adj - adjacency list of given graph;
// transposed_adj - adjacency list of the transpose of the given graph.
vector<vector<int>> adj, transposed_adj;
// With the help of the 'dfs1' function, we will memorise in the vector 'order'
// the nodes of the initial given graph in the increasing order of their exit times
// from the DFS tree, i.e. in reversed topological order of the given graph.
vector<int> order;
// Quite self-explanatory...
bitset<MAX_NODE_IDX + 1> was_visited;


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
    order.emplace_back(vertex);
}


void dfs2(const int vertex, vector<int> &cur_SCC)
{
    was_visited[vertex] = true;
    cur_SCC.emplace_back(vertex);

    for (const int transposed_adj_vertex : transposed_adj[vertex])
    {
        if (!was_visited[transposed_adj_vertex])
        {
            dfs2(transposed_adj_vertex, cur_SCC);
        }
    }
}


void Kosaraju()
{
    vector<vector<int>> SCCs;
    SCCs.reserve(N);

    for (int node = 1; node <= N; ++node)
    {
        if (!was_visited[node])
        {
            dfs1(node);
        }
    }

    was_visited.reset();
    // Since we need to traverse the nodes in topological order for the second DFS, and since 'order'
    // will contain the nodes in the reversed topological order after the first DFS, I find it the
    // easiest and most elegant to just reverse the vector ('order') with the STL function.
    // Can also use a stack or whatever if you don't need the other features of std::vector, ig.
    reverse(begin(order), end(order));
    for (const int vertex : order)
    {
        if (!was_visited[vertex])
        {
            vector<int> cur_SCC;
            dfs2(vertex, cur_SCC);
            SCCs.emplace_back(cur_SCC);
        }
    }

    // Print the number of SCCs and then the SCCs themselves (in whatever order).
    cout << SCCs.size() << "\n";
    for (const auto &SCC : SCCs)
    {
        for (const int vertex : SCC)
        {
            cout << vertex << " ";
        }
        cout << "\n";
    }
}


int main()
{
    cin >> N >> M;

    adj.resize(N + 1), transposed_adj.resize(N + 1);
    while (M--)
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        transposed_adj[y].emplace_back(x);
    }

    Kosaraju();
}
