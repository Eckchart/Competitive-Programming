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
        string q;
        cin >> q;
        int occ['C' + 1]{};
        for (const auto chr : q)
        {
            ++occ[chr];
        }
        if (occ['B'] == occ['A'] + occ['C'])
        {
            cout << "yes\n";
        }
        else
        {
            cout << "no\n";
        }
    }
}
