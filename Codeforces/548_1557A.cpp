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
    cout.precision(8);
    cout.flags(ios::fixed);

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;

        vector<ll> a(n);
        ll tot_sum{};
        for (auto &nr : a)
        {
            cin >> nr;
            tot_sum += nr;
        }

        const int max_nr = *max_element(begin(a), end(a));
        cout << max_nr + ((double)tot_sum - max_nr) / (n - 1) << "\n";
    }
}
