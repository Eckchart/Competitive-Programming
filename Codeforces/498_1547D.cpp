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

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> x(n);
        for (auto &nr : x)
        {
            cin >> nr;
        }

        vector<int> y{0};
        y.reserve(n);
        for (int i = 0, prev_nr = y.back() && x[i++]; i < n; prev_nr = y.back() ^ x[i++])
        {
            bitset<30> bin_prev_nr(prev_nr), bin_cur_nr(x[i]), res;
            for (int j = 0; j < 30; ++j)
            {
                res[j] = bin_prev_nr[j] == 1 && bin_cur_nr[j] == 0;
            }
            y.emplace_back(res.to_ulong());
        }

        for (const auto nr : y)
        {
            cout << nr << " ";
        }
        cout << "\n";
    }
}
