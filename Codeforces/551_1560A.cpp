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
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);    

    vector<int> good_nrs;
    for (int nr = 1; nr <= 1666; ++nr)
    {
        if (nr % 3 == 0 || nr % 10 == 3)
        {
            continue;
        }
        good_nrs.emplace_back(nr);
    }

    int t;
    cin >> t;
    while (t--)
    {
        int k;
        cin >> k;

        cout << good_nrs[k - 1] << "\n";
    }
}
