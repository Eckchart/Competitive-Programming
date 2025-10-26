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

        int max_nr_occ{}, occ[101]{};
        while (n--)
        {
            int nr;
            cin >> nr;

            max_nr_occ = max(max_nr_occ, ++occ[nr]);
        }

        cout << max_nr_occ << "\n";
    }
}
