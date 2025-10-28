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
vector<bool> was_visited;
vector<int> entry_time, exit_time;


void dfs(const int vertex)
{
    static int dfs_timer{};

    entry_time[vertex] = dfs_timer++;
    was_visited[vertex] = true;

    for (const int adj_vertex : adj[vertex])
    {
        if (!was_visited[adj_vertex])
        {
            dfs(adj_vertex);
        }
    }
    exit_time[vertex] = dfs_timer++;
}


int main()
{
    ifstream cin("maimute.in");
    ofstream cout("maimute.out");

    int N;
    cin >> N;
    int aux = N;

    adj.resize(N + 1), entry_time.resize(N + 1), exit_time.resize(N + 1), was_visited.resize(N + 1);
    while (--N)
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        adj[y].emplace_back(x);
    }

    dfs(1);

    int M;
    cin >> M;

    while (M--)
    {
        int x, y;
        cin >> x >> y;

        // Consider node 'x' as the ancestor, and node 'y' as the descendant.
        if (entry_time[x] > entry_time[y])
        {
            swap(x, y);
        }
        cout << (entry_time[x] < entry_time[y] && exit_time[x] > exit_time[y] ? "DA\n" : "NU\n");
    }
}
