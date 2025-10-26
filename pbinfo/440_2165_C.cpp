#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("graf1.in");
    ofstream cout("graf1.out");

    int N, M, X, Y;
    cin >> N >> M >> X >> Y;

    vector<vector<int>> adj(N + 1);
    while (M--)
    {
        int a, b;
        cin >> a >> b;

        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }

    vector<vector<int>> min_dist(2, vector<int>(N + 1));

    auto bfs = [&](const int start_node, const bool option) -> void
    {
        queue<int> nodes;
        nodes.emplace(start_node);
        while (!nodes.empty())
        {
            const int cur_node = nodes.front();
            nodes.pop();

            for (const int adj_node : adj[cur_node])
            {
                if (min_dist[option][adj_node] == 0 && adj_node != start_node)
                {
                    min_dist[option][adj_node] = min_dist[option][cur_node] + 1;
                    nodes.emplace(adj_node);
                }
            }
        }
    };

    bfs(X, 0);
    bfs(Y, 1);

    vector<vector<int>> nodes_with_dist(min_dist[0][Y] + 1);
    for (int node = 1; node <= N; ++node)
    {
        if (min_dist[0][node] + min_dist[1][node] == min_dist[0][Y])
        {
            // Since we can "uniquely determine" dist2 from dist1, it is enough to
            // do it like this, rather than with an std::map.
            nodes_with_dist[min_dist[0][node]].emplace_back(node);
        }
    }
    vector<bool> is_solution_node(N + 1);
    for (int dist = 0; dist <= min_dist[0][Y]; ++dist)
    {
        if (nodes_with_dist[dist].size() == 1)  // Still O(N), even with this, if you think about it a bit ;)
        {
            is_solution_node[nodes_with_dist[dist].front()] = true;
        }
    }
    
    cout << count(begin(is_solution_node), end(is_solution_node), 1) << "\n";
    for (int node = 1; node <= N; ++node)
    {
        if (is_solution_node[node])
        {
            cout << node << " ";
        }
    }
}
