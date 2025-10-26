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


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int n, m;
    cin >> n >> m;
    vector<vector<pi>> adj(n + 1);
    while (m--)
    {
        int a, b, w;
        cin >> a >> b >> w;
        adj[a].emplace_back(b, w);
        adj[b].emplace_back(a, w);
    }

    vector<int> prev(n + 1);
    static const ll INF = 1e18;
    vector<ll> dists(n + 1, INF);
    auto Dijkstra = [&](const int start_vertex) -> void
    {
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> unmarked_nodes;
        dists[start_vertex] = 0;
        unmarked_nodes.emplace(dists[start_vertex], start_vertex);
        while (!unmarked_nodes.empty())
        {
            const ll cur_dist = unmarked_nodes.top().first;
            const int cur_node = unmarked_nodes.top().second;
            unmarked_nodes.pop();
            if (cur_dist ^ dists[cur_node])
            {
                continue;
            }
            for (const auto &edge : adj[cur_node])
            {
                const int adj_node = edge.first, weight = edge.second;
                if (cur_dist + weight < dists[adj_node])
                {
                    dists[adj_node] = cur_dist + weight;
                    prev[adj_node] = cur_node;
                    unmarked_nodes.emplace(dists[adj_node], adj_node);
                }
            }
        }
    };

    Dijkstra(1);
    if (dists[n] == INF)
    {
        cout << "-1";
        return 0;
    }
    stack<int> path;
    for (int cur_vertex = n; cur_vertex; path.emplace(cur_vertex), cur_vertex = prev[cur_vertex])
        ;
    for ( ; !path.empty(); path.pop())
    {
        cout << path.top() << " ";
    }
}
