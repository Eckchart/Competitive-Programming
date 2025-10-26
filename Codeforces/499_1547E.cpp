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


// Sort in increasing order by difference between the air's conditioner temperature and its position.
struct comp2
{
    inline bool operator()(const pi &e1, const pi &e2)
    {
        if (e1.first - e1.second == e2.first - e2.second)
        {
            if (e1.second == e2.second)
            {
                return e1.first < e2.first;
            }
            return e1.second < e2.second;
        }
        return e1.second - e1.first < e2.second - e2.first;
    }
};


// Sort in increasing order by sum.
struct comp
{
    inline bool operator()(const pi &e1, const pi &e2)
    {
        if (e1.first + e1.second == e2.first + e2.second)
        {
            if (e1.second == e2.second)
            {
                return e1.first < e2.first;
            }
            return e1.second < e2.second;
        }
        return e1.first + e1.second < e2.first + e2.second;
    }
};


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int q;
    cin >> q;

    while (q--)
    {
        int n, k;
        cin >> n >> k;

        vector<int> a(k), t(k);
        for (int i = 0; i < k; ++i)
        {
            cin >> a[i];
        }
        for (int i = 0; i < k; ++i)
        {
            cin >> t[i];
        }

        set<pi, comp> lower_eq;
        priority_queue<pi, vector<pi>, greater<pi>> by_pos;
        for (int i = 0; i < k; ++i)
        {
            lower_eq.emplace(a[i], t[i]);
            by_pos.emplace(a[i], t[i]);
        }
        set<pi, comp2> higher;
        for (int pos = 1; pos <= n; ++pos)
        {
            int val1 = 2e9, val2 = 2e9;
            if (!lower_eq.empty())
            {
                val1 = begin(lower_eq)->first + begin(lower_eq)->second;
            }
            if (!higher.empty())
            {
                val2 = begin(higher)->second - begin(higher)->first;
            }
            cout << min(val1 - pos, val2 + pos) << " ";
            if (!by_pos.empty() && by_pos.top().first == pos)
            {
                    /* assert(!lower_eq.empty()); */
                auto to_change = lower_eq.find(by_pos.top());
                higher.emplace(*to_change);
                lower_eq.erase(to_change);
                by_pos.pop();
            }
        }
        cout << "\n";
    }
}
