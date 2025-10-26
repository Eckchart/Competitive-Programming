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

        int min_nr = 2e9, occ[101]{};
        while (n--)
        {
            int nr;
            cin >> nr;

            min_nr = min(min_nr, nr);
            ++occ[nr];
        }

        cout << accumulate(begin(occ), end(occ), 0) - occ[min_nr] << "\n";
    }
}
