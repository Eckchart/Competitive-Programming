#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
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
int n, m;


struct Node
{
    int node, time, weight;

    bool operator()(const Node &lhs, const Node &rhs)
    {
        return lhs.weight + lhs.time > rhs.weight + rhs.time;
    }
};
vector<vector<Node>> adj;


pii Dijkstra(const int start_node, const int end_node)
{
    priority_queue<Node, vector<Node>, Node> unmarked_nodes;
    vector<pii> shortest_dist(n + 1, {INF, INF});
    shortest_dist[start_node] = {0, 0};
    unmarked_nodes.push({start_node, 0, 0});

    while (!unmarked_nodes.empty())
    {
        const int cur_node = unmarked_nodes.top().node;
        const int cur_time = unmarked_nodes.top().time;
        const int cur_weight = unmarked_nodes.top().weight;
        unmarked_nodes.pop();

        if (cur_node == end_node)
        {
            return {cur_weight, cur_time};
        }
        if (cur_time + cur_weight != shortest_dist[cur_node].first + shortest_dist[cur_node].second)
        {
            continue;
        }

        for (const Node &_adj_node : adj[cur_node])
        {
            const int adj_node = _adj_node.node;
            const int adj_time = _adj_node.time;
            const int adj_weight = _adj_node.weight;

            if (cur_time + cur_weight + adj_time + adj_weight < shortest_dist[adj_node].first + shortest_dist[adj_node].second)
            {
                shortest_dist[adj_node] = {cur_time + adj_time, cur_weight + adj_weight};
                unmarked_nodes.push({adj_node, shortest_dist[adj_node].first, shortest_dist[adj_node].second});
            }
        }
    }

    // It is sure that 'shortest_dist[end_node] = {INF, INF}' if we get here (i.e. there is no
    // path from 'start_node' to 'end_node').
    return {-1, -1};
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        cin >> n >> m;
        adj.resize(n + 1);

        while (m--)
        {
            int a, b, c, d;
            cin >> a >> b >> c >> d;

            adj[a].push_back({b, c, d});
            adj[b].push_back({a, c, d});
        }

        int q;
        cin >> q;

        while (q--)
        {
            int start, end;
            cin >> start >> end;

            pii res = Dijkstra(start, end);
            if (res.first == -1)
            {
                cout << "No Path.\n";
            }
            else
            {
                cout << "Distance and time to reach destination is " << res.first << " & " << res.second << ".\n";
            }
        }
    
        adj.clear();
        if (t)
        {
            cout << "\n";
        }
    }
}

//  Can also be solved with Roy-Floyd and probably some other such algorithms, a bit modified.
