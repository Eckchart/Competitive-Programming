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


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<int> a(n);
        map<int, vector<int>> idx;
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
            idx[a[i]].emplace_back(i);
        }
        auto b = a;
        sort(begin(b), end(b));
        vector<array<int, 3>> actions;
        int l{};
        for (const int nr : b)
        {
                /* assert(idx[nr].back() >= l); */
            actions.push_back({l + 1, n, idx[nr].back() - l});
            rotate(begin(a) + l, begin(a) + (l + idx[nr].back() - l), end(a));
            idx.clear();
            for (int i = l + 1; i < n; ++i)
            {
                idx[a[i]].emplace_back(i);
            }
            ++l;
        }
        vector<array<int, 3>> new_vec;
        for (const auto &action : actions)
        {
            if (action[2])
            {
                new_vec.emplace_back(action);
            }
        }
        actions.swap(new_vec);
        cout << actions.size() << "\n";
        for (const auto &action : actions)
        {
            cout << action[0] << " " << action[1] << " " << action[2] << "\n";
        }
    }
}
