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


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n, m;
    while (cin >> n >> m, n)
    {
        vector<int> in_deg(n + 1);
        vector<vector<int>> adj(n + 1);
        while (m--)
        {
            int x, y;
            cin >> x >> y;

            adj[x].emplace_back(y);
            ++in_deg[y];
        }

        static auto Kahn = [&]() -> void
        {
            queue<int> in0_nodes;
                /* assert(in0_nodes.empty()); */
            for (int node = 1; node <= n; ++node)
            {
                if (in_deg[node] == 0)
                {
                    in0_nodes.emplace(node);
                }
            }

            vector<int> top_order;
                /* assert(top_order.empty()); */
            while (!in0_nodes.empty())
            {
                const int cur_node = in0_nodes.front();
                in0_nodes.pop();
                top_order.emplace_back(cur_node);

                for (const int adj_node : adj[cur_node])
                {
                    if (--in_deg[adj_node] == 0)
                    {
                        in0_nodes.emplace(adj_node);
                    }
                }
            }

            if (top_order.size() == n)
            {
                for (const int node : top_order)
                {
                    cout << node << "\n";
                }
            }
            else
            {
                cout << "IMPOSSIBLE\n";
            }
        };

        Kahn();
    }
}
