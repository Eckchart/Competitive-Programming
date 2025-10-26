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
        set<pi> nrs;
        for (int i = 0; i < n; ++i)
        {
            int nr;
            cin >> nr;
            if (!nr)
            {
                continue;
            }
            nrs.emplace(nr, i);
        }
        vector<pi> talks;
        int nr_elems{nrs.size()};
        while (nr_elems > 1)
        {
            talks.emplace_back(begin(nrs)->second, prev(end(nrs))->second);
            const pi to_ins1 = {begin(nrs)->first - 1, begin(nrs)->second};
            const pi to_ins2 = {prev(end(nrs))->first - 1, prev(end(nrs))->second};
            nrs.erase(begin(nrs));
            nrs.erase(prev(end(nrs)));
            if (to_ins1.first)
            {
                nrs.emplace(to_ins1);
            }
            else
            {
                --nr_elems;
            }
            if (to_ins2.first)
            {
                nrs.emplace(to_ins2);
            }
            else
            {
                // This is also important for a test like '1 3 1 1 1'.
                --nr_elems;
            }
        }
        cout << talks.size() << "\n";
        for (auto &talk : talks)
        {
            cout << ++talk.first << " " << ++talk.second << "\n";
        }
    }
}
