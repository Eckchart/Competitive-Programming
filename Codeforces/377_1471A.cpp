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
        int n, x;
        cin >> n >> x;

        ll res_max{}, res_min{};
        while (n--)
        {
            int nr;
            cin >> nr;

            res_max += (nr + x - 1) / x;
            res_min += nr;
        }
        res_min = (res_min + x - 1) / x;
        
        cout << res_min << " " << res_max << "\n";
    }
}
