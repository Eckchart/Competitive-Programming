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

        vector<int> a(n), b(n);
        for (auto &nr : a)
        {
            cin >> nr;
        }
        // int occ_sec[101]{};
        for (auto &nr : b)
        {
            cin >> nr;
            // ++occ_sec[nr];
        }
        if (accumulate(begin(a), end(a), 0) ^ accumulate(begin(b), end(b), 0))
        {
            cout << "-1\n";
            continue;
        }

        vector<pi> add;
        for (int i = 0; i < n; ++i)
        {
            if ((a[i] ^ b[i]) && a[i] < b[i])
            {
                add.emplace_back(i, b[i] - a[i]);
            }
        }
        vector<pi> ops;
        for (int i = 0; i < n; ++i)
        {
            if ((a[i] ^ b[i]) && a[i] > b[i])
            {
                while (a[i] ^ b[i])
                {
                    assert(!add.empty());
                    for (int j = 0; j < min(a[i] - b[i], add.back().second); ++j, --add.back().second, --a[i])
                    {
                        ops.emplace_back(i + 1, add.back().first + 1);
                    }
                    if (add.back().second == 0)
                    {
                        add.pop_back();
                    }
                }
            }
        }

        cout << ops.size() << "\n";
        for (const auto &op : ops)
        {
            cout << op.first << " " << op.second << "\n";
        }
    }
}
