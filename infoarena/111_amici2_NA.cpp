#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("amici2.in");
ofstream cout("amici2.out");
#endif
#define cin ::cin
#define cout ::cout
 
 
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int N, M;
        cin >> N >> M;
        vector<vector<int>> adj(N + 1);
        while (M--)
        {
            int x, y;
            cin >> x >> y;
            adj[x].emplace_back(y);
            adj[y].emplace_back(x);
        }
        queue<int> nodes;
        nodes.emplace(1);
        vector<int> dist_to(N + 1);
        int max_dist{};
        while (!nodes.empty())
        {
            const int cnode = nodes.front();
            nodes.pop();
            for (const int anode : adj[cnode])
            {
                if (dist_to[anode] == 0)
                {
                    max_dist = max(max_dist, dist_to[anode] = dist_to[cnode] + 1);
                    nodes.emplace(anode);
                }
            }
        }
        int p2;
        for (p2 = 1; p2 < max_dist; p2 *= 2)
            ;
        cout << 31 - __builtin_clz(p2) << "\n";
    }
}
