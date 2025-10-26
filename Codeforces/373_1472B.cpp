#include <bits/stdc++.h>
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

        int tot_sum{};
        vector<int> nrs(n);
        int occ[3]{};
        for (int &nr : nrs)
        {
            cin >> nr;

            ++occ[nr];
            tot_sum += nr;
        }

        if (tot_sum % 2)
        {
            cout << "NO\n";
        }
        else if (occ[2] % 2 == 0)
        {
            assert(occ[1] % 2 == 0);
            cout << "YES\n";
        }
        else
        {
            if (occ[1])
            {
                assert(occ[1] % 2 == 0);
                cout << "YES\n";
            }
            else
            {
                cout << "NO\n";
            }
        }
    }
}
