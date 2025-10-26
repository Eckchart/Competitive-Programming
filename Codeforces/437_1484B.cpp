#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> nrs(n);
        int max_nr{};
        for (auto &nr : nrs)
        {
            cin >> nr;

            max_nr = max(max_nr, nr);
        }

        bool is_in_ap{true};
        const int diff = nrs[1] - nrs[0];
        for (int i = 2; i < n && is_in_ap; ++i)
        {
            is_in_ap &= nrs[i] - nrs[i - 1] == diff;
        }
        if (is_in_ap)
        {
            cout << "0\n";
            continue;
        }

        // .first = positive;
        // .second = negative.
        pi vals = {-2e9, -2e9};
        bool have_sol{true};
        for (int i = 1; i < n && have_sol; ++i)
        {
            const int diff = nrs[i] - nrs[i - 1];

            if (diff >= 0)
            {
                if (vals.first == -2e9)
                {
                    vals.first = diff;
                }
                else if (vals.first != diff)
                {
                    have_sol = false;
                }
            }
            else
            {
                if (vals.second == -2e9)
                {
                    vals.second = diff;
                }
                else if (vals.second != diff)
                {
                    have_sol = false;
                }
            }
        }
        
        if (!have_sol)
        {
            cout << "-1\n";
        }
        else
        {
            const int m = vals.first - vals.second;
            if (max_nr >= m)
            {
                cout << "-1\n";
            }
            else
            {
                const int c = vals.first;
                cout << m << " " << c << "\n";
            }
        }
    }
}
