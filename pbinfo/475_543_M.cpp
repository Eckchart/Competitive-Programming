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
vector<vector<int>> adj;
vector<int> side;
bool is_bipartite = true;


void dfs(const int vertex, const int color)
{
    side[vertex] = color;

    for (const int adj_node : adj[vertex])
    {
        if (side[adj_node] == side[vertex])
        {
            is_bipartite = false;
        }
        else if (side[adj_node] == 0)
        {
            dfs(adj_node, color ^ 3);
        }
    }
}


int main()
{
    ifstream cin("bipartit2.in");
    ofstream cout("bipartit2.out");

    int n, m;
    cin >> n >> m;

    adj.resize(n + 1), side.resize(n + 1);
    while (m--)
    {
        int i, j;
        cin >> i >> j;

        adj[i].emplace_back(j);
        adj[j].emplace_back(i);
    }

    dfs(1, 1);
    if (!is_bipartite)
    {
        cout << "NU";
        return 0;
    }
    
    cout << "DA\n";
    for (int node = 1; node <= n; ++node)
    {
        if (side[node] == 1)
        {
            cout << node << " ";
        }
    }
    cout << "\n";
    for (int node = 1; node <= n; ++node)
    {
        if (side[node] == 2)
        {
            cout << node << " ";
        }
    }
}
