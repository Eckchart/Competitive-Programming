// Prim's algorithm:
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
ifstream cin("oracol.in");
ofstream cout("oracol.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N;
    cin >> N;
    vector<vector<int>> cost(N + 1, vector<int>(N + 1));
    for (int i = 0; i + 1 <= N; ++i)
    {
        for (int j = i + 1; j <= N; ++j)
        {
            int cur_cost;
            cin >> cur_cost;
            cost[i][j] = cost[j][i] = cur_cost;
        }
    }
    const int INF = 2e9;
    vector<bool> added(N + 1);
    vector<int> min_edge_cost(N + 1, INF);
    min_edge_cost[0] = 0;
    int res_cost{};
    while (true)
    {
        int cmin_node = -1;
        for (int node = 0; node <= N; ++node)
        {
            if (!added[node] && (cmin_node == -1 || min_edge_cost[node] < min_edge_cost[cmin_node]))
            {
                cmin_node = node;
            }
        }
        if (cmin_node == -1)
        {
            break;
        }
        added[cmin_node] = true;
        res_cost += min_edge_cost[cmin_node];
        for (int anode = 0; anode <= N; ++anode)
        {
            if (added[anode])
            {
                continue;
            }
            min_edge_cost[anode] = min(min_edge_cost[anode], cost[cmin_node][anode]);
        }
    }
    cout << res_cost;
}
