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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> b(n + 2);
        ll tot_sum{};
        map<ll, int> occ;
        for (auto &nr : b)
        {
            cin >> nr;

            tot_sum += nr;
            ++occ[nr];
        }

        if (n == 1)
        {
            if (b[0] == b[1] || b[0] == b[2])
            {
                cout << b[0] << "\n";
            }
            else if (b[1] == b[2])
            {
                cout << b[1] << "\n";
            }
            continue;
        }

        set<ll> sums_without_x;
        for (const int nr : b)
        {
            sums_without_x.emplace(tot_sum - nr);
        }

        bool found_sol{false};
        for (const ll sum_without_x : sums_without_x)
        {
            if (sum_without_x & 1)
            {
                continue;
            }

            const int x = tot_sum - sum_without_x, other_nr = sum_without_x / 2;
            if (occ.count(other_nr) && ((occ[other_nr] == 1 && x != other_nr) || (occ[other_nr] == 2 && x == other_nr)))
            {
                // Found sol!.,,
                found_sol = true;

                --occ[x], --occ[other_nr];
                for (const int nr : b)
                {
                    if (nr == x && occ[x])
                    {
                        cout << x << " ";
                        --occ[x];
                    }
                    else if (nr == other_nr && occ[other_nr])
                    {
                        cout << other_nr << " ";
                        --occ[other_nr];
                    }
                    else if (nr != x && nr != other_nr)
                    {
                        cout << nr << " ";
                    }
                }
                cout << "\n";
                
                break;
            }
        }

        if (!found_sol)
        {
            cout << "-1\n";
        }
    }
}
