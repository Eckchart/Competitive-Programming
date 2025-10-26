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

    int t;
    cin >> t;
    while (t--)
    {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (auto &nr : a)
        {
            cin >> nr;
        }
        map<int, int> pos_sorted;
        vector<int> sorted_nrs(a);
        sort(begin(sorted_nrs), end(sorted_nrs));
        for (int i = 0; i < n; ++i)
        {
            pos_sorted[sorted_nrs[i]] = i;
        }
        vector<vector<int>> subarrs;
        vector<int> cur_subarr;
        for (int i = 0; i < n; )
        {
            do
            {
                cur_subarr.emplace_back(a[i++]);
            } while (i < n && pos_sorted[a[i]] == pos_sorted[a[i - 1]] + 1);
            subarrs.emplace_back(move(cur_subarr));
        }
        cout << (k < subarrs.size() ? "nO\n" : "yEs\n");
    }
}
