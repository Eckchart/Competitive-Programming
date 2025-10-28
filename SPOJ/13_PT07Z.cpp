#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR_NODES = 1e4;
pi cur_max_path_len;
vector<vector<int>> adj;
bitset<MAX_NR_NODES + 1> was_visited;


void dfs(const int vertex, const int cur_path_len = 0)
{
    was_visited[vertex] = 1;
    if (cur_path_len >= cur_max_path_len.first)
    {
        cur_max_path_len = {cur_path_len, vertex};
    }

    for (const int adj_node : adj[vertex])
    {
        if (!was_visited[adj_node])
        {
            dfs(adj_node, cur_path_len + 1);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;
    adj.resize(N + 1);

    while (--N)
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        adj[y].emplace_back(x);
    }

    dfs(1);
    was_visited.reset();
    dfs(cur_max_path_len.second);

    cout << cur_max_path_len.first;
}
