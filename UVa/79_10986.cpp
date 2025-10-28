#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int INF = 0x3f3f3f3f;
vector<vector<pii>> adj;
vector<int> cur_shortest_dist;
int n, m, S, T;


int Dijkstra()
{
    priority_queue<pii, vector<pii>, greater<pii>> unmarked_nodes;
    unmarked_nodes.push({0, S});
    cur_shortest_dist.assign(n, INF);
    cur_shortest_dist[S] = 0;

    while (!unmarked_nodes.empty())
    {
        const int cur_vertex = unmarked_nodes.top().second, dist_from_start_node = unmarked_nodes.top().first;
        unmarked_nodes.pop();

        // The reasons why you don't need to switch these 2 'if's, and the program still remains correct,
        // are not that trivial at all. Basically the reason is that of all times we visited a certain
        // node (and pushed it into the priority_queue, with the new cur_shortest_dist, after having relaxed
        // it), the *first time* we *extract* the pair containing *that* node from the priority_queue will
        // actually give us the pair with the shortest (and thus, correct) distance from the source vertex,
        // this is true because the priority_queue is simply ordered that way (i.e. in increasing order
        // by the distance from the source vertex).
        if (cur_vertex == T)
        {
            return cur_shortest_dist[T];
        }
        if (dist_from_start_node != cur_shortest_dist[cur_vertex])
        {
            continue;
        }

        for (const auto &edge : adj[cur_vertex])
        {
            const int adj_vertex = edge.first, weight = edge.second;

            if (dist_from_start_node + weight < cur_shortest_dist[adj_vertex])
            {
                cur_shortest_dist[adj_vertex] = dist_from_start_node + weight;
                unmarked_nodes.push({cur_shortest_dist[adj_vertex], adj_vertex});
            }
        }
    }

    return -1;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N;
    cin >> N;

    for (int CASE_NR = 1; CASE_NR <= N; ++CASE_NR)
    {
        cin >> n >> m >> S >> T;
        adj.resize(n);

        while (m--)
        {
            int x, y, weight;
            cin >> x >> y >> weight;

            adj[x].push_back({y, weight});
            adj[y].push_back({x, weight});
        }

        cout << "Case #" << CASE_NR << ": ";
        const int res = Dijkstra();
        if (res == -1)
        {
            cout << "unreachable\n";
        }
        else
        {
            cout << res << "\n";
        }

        adj.clear();
    }
}
