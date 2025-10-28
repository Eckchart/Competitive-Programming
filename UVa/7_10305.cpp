#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
vector<vector<short>> adj;
vector<short> top_sorting;
vector<bool> is_visited;


void dfs(const short &v)
{
    is_visited[v] = 1;
    for (const short &adj_v : adj[v])
    {
        if (!is_visited[adj_v])
        {
            dfs(adj_v);
        }
    }
    top_sorting.emplace_back(v);
}


void top_sort(const short &n)
{
    for (short v = 1; v <= n; ++v)
    {
        if (!is_visited[v])
        {
            dfs(v);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n, m;
    // Or '... && m', same thing.
    while (cin >> n >> m && n)
    {
        adj.resize(n + 1);
        is_visited.resize(n + 1);

        while (m--)
        {
            short x, y;
            cin >> x >> y;
            adj[x].emplace_back(y);
        }
        
        top_sort(n);

        for (auto node = top_sorting.rbegin(); node != top_sorting.rend(); ++node)
        {
            cout << *node << " ";
        }
        cout << "\n";

        // Reset for next (possible) input.
        adj.clear();
        is_visited.clear();
        top_sorting.clear();
    }
}
