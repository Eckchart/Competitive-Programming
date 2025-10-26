#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_N = 1e5;
bitset<MAX_N + 1> was_visited;
vector<vector<int>> adj;
double res;


void dfs(const int vertex, const int depth, const double prob)
{
    was_visited[vertex] = 1;

    bool has_children{false};
    for (const int adj_vertex : adj[vertex])
    {
        if (!was_visited[adj_vertex])
        {
            const int nr_children = adj[vertex].size() - (vertex != 1);
            dfs(adj_vertex, depth + 1, prob * 1.0 / nr_children);
            has_children = true;
        }
    }

    // Leaf.
    if (!has_children)
    {
        res += depth * prob;
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(6);
    cout.flags(ios::fixed);

    int n;
    cin >> n;

    adj.resize(n + 1);
    while (--n)
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        adj[y].emplace_back(x);
    }

    dfs(1, 0, 1);

    cout << res;
}
