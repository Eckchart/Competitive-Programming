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
// #define LOCAL
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
// #define LOCAL2
#ifdef LOCAL2
    const auto Start = chrono::high_resolution_clock::now();
#endif


    int n;
    cin >> n;
    vector<pi> pnts(n);
    for (auto &pnt : pnts)
    {
        cin >> pnt.first >> pnt.second;
    }
    if (n <= 3)
    {
        cout << "YES";
        return 0;
    }

    auto are_collinear = [](const ll x1, const ll y1, const ll x2, const ll y2, const ll x3, const ll y3) -> bool
    {
        return (y1 - y2) * (x1 - x3) == (y1 - y3) * (x1 - x2);
    };

    vector<pi> new_pnts;
    new_pnts.reserve(n);
    for (int q = 0; q < 3; ++q, new_pnts.clear())
    {
        int len_new_pnts{};
        for (int i = 2; i < n; ++i)
        {
            if (!are_collinear(pnts[0].first, pnts[0].second, pnts[1].first, pnts[1].second, pnts[i].first, pnts[i].second))
            {
                new_pnts.emplace_back(pnts[i]);
                ++len_new_pnts;
            }
        }
        bool is_good{true};
        for (int i = 2; i < len_new_pnts && is_good; ++i)
        {
            is_good &= are_collinear(new_pnts[0].first, new_pnts[0].second, new_pnts[1].first, new_pnts[1].second, new_pnts[i].first, new_pnts[i].second);
        }
        
        if (is_good)
        {
            cout << "YES";
            return 0;
        }
        rotate(begin(pnts), begin(pnts) + 1, begin(pnts) + 3);
    }
    cout << "NO";


#ifdef LOCAL2
    const auto End = chrono::high_resolution_clock::now();
    cerr << "TIME TAKEN: " << setprecision(9) << fixed << chrono::duration<ld>(End - Start).count() << "s.\n";
#endif
}
