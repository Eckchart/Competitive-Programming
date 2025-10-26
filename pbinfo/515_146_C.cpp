#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifndef LOCAL
ifstream cin("graph.in");
ofstream cout("graph.out");
#endif


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int N, M;
    ::cin >> N >> M;
    vector<int> in_deg(N + 1);
    // sds = shortest distances.
    vector<vector<int>> sds(N + 1, vector<int>(N + 1, 1e9));
    vector<vector<pi>> adj(N + 1);
    while (M--)
    {
        int A, B, C;
        ::cin >> A >> B >> C;

        adj[A].emplace_back(B, C);
        ++in_deg[B];
    }

    queue<int> in0_nodes;
    for (int node = 1; node <= N; ++node)
    {
        if (in_deg[node] == 0)
        {
            in0_nodes.emplace(node);
        }
    }
    vector<int> top_sort;
    static vector<int> top_sort_idx(N + 1);
    while (!in0_nodes.empty())
    {
        const int cur_node = in0_nodes.front();
        in0_nodes.pop();
        top_sort.emplace_back(cur_node);
        static int cur_top_sort_idx{};
        top_sort_idx[cur_node] = cur_top_sort_idx++;
        for (const auto &adj_edge : adj[cur_node])
        {
            if (--in_deg[adj_edge.first] == 0)
            {
                in0_nodes.emplace(adj_edge.first);
            }
        }
    }

    for (const int start_node : top_sort)
    {
        sds[start_node][start_node] = 0;
        struct comp
        {
            inline bool operator()(const int node1, const int node2)
            {
                return top_sort_idx[node1] > top_sort_idx[node2];
            }
        };
        priority_queue<int, vector<int>, comp> to_visit;
        to_visit.emplace(start_node);
        vector<bool> was_enqueued(N + 1);
        while (!to_visit.empty())
        {
            const int cur_node = to_visit.top();
            to_visit.pop();
            for (const auto &adj_edge : adj[cur_node])
            {
                const int succ_node = adj_edge.first, weight = adj_edge.second;
                sds[start_node][succ_node] = min(sds[start_node][succ_node], sds[start_node][cur_node] + weight);
                if (!was_enqueued[succ_node])
                {
                    to_visit.emplace(succ_node);
                }
                was_enqueued[succ_node] = true;
            }
        }
    }

    for (int node1 = 1; node1 <= N; ++node1)
    {
        for (int node2 = 1; node2 <= N; ++node2)
        {
            if (sds[node1][node2] == 1e9)
            {
                ::cout << &("x \0x\n"[3 * (node2 == N)]);
            }
            else
            {
                ::cout << sds[node1][node2] << " \n"[node2 == N];
            }
        }
    }
}
