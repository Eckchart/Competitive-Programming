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
    cin >> n >> m;

    vector<vector<bool>> exists_path(n + 1, vector<bool>(n + 1));
    while (m--)
    {
        int x, y;
        cin >> x >> y;

        exists_path[x][y] = true;
    }

    auto Roy_Floyd = [&]() -> void
    {
        for (int k = 1; k <= n; ++k)
        {
            for (int i = 1; i <= n; ++i)
            {
                for (int j = 1; j <= n; ++j)
                {
                    exists_path[i][j] = exists_path[i][j] | (exists_path[i][k] & exists_path[k][j]);
                }
            }
        }
    };

    Roy_Floyd();
    for (int node1 = 1; node1 <= n; ++node1)
    {
        for (int node2 = 1; node2 <= n; ++node2)
        {
            cout << exists_path[node1][node2] << " \n"[node2 == n];
        }
    }
}
