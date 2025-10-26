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

    int n;
    cin >> n;

    vector<int> nrs(n), idx(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> nrs[i];
        idx[nrs[i] - 1] = i;
    }

    // prng - pseudorandom number generator.
    mt19937 prng(chrono::high_resolution_clock::now().time_since_epoch().count());
    // Beginning value of 'wins' vector doesn't matter because we *always* visit states
    // we've *already* visited (i.e. we esentially go through a reverse topological ordering
    // in the style of Kahn's algorithm (which we can do, since it is quite obvious the graph is a DAG)).
    vector<int> wins(n, uniform_int_distribution<int>(-(1ll << 31), (1ll << 31) - 1)(prng));
    for (int nr = n; nr >= 1; --nr)
    {
        bool all_neighs_win{true};
        const int start = idx[nr - 1];
        for (int i = start; i >= 0 && all_neighs_win; i -= nr)
        {
            if (nrs[i] > nr)
            {
                // 'all_neighs_win = wins[nrs[i] - 1]' also obviously works.
                all_neighs_win &= wins[i];
            }
        }
        for (int i = start; i < n && all_neighs_win; i += nr)
        {
            if (nrs[i] > nr)
            {
                // 'all_neighs_win = wins[nrs[i] - 1]' also obviously works.
                all_neighs_win &= wins[i];
            }
        }
        wins[start] = !all_neighs_win;
    }

    for (const bool win : wins)
    {
        cout << (win ? "A" : "B");
    }
}
