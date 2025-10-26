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


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int n, m;
    cin >> n >> m;
    vector<set<int>> adj(n + 1);
    while (m--)
    {
        int u, v;
        cin >> u >> v;

        adj[u].emplace(v);
        adj[v].emplace(u);
    }

    int ans{};
    vector<bool> remains(n + 1);
    for (int node = 1; node <= n; ++node)
    {
        ans += (remains[node] = (adj[node].empty()) || (*prev(end(adj[node])) < node));
    }
    int q;
    cin >> q;
    while (q--)
    {
        int type;
        cin >> type;

        if (type == 1)
        {
            int u, v;
            cin >> u >> v;
            if (u > v)
            {
                swap(u, v);
            }
            ans -= remains[u];
            remains[u] = false;
            adj[u].emplace(v);
            adj[v].emplace(u);
        }
        else if (type == 2)
        {
            int u, v;
            cin >> u >> v;
            if (u > v)
            {
                swap(u, v);
            }
            assert(remains[u] == false);
            adj[u].erase(v);
            if (adj[u].empty() || *prev(end(adj[u])) < u)
            {
                remains[u] = true;
                ++ans;
            }
            adj[v].erase(u);
        }
        else  // type = 3
        {
            cout << ans << '\n';
        }
    }
}
