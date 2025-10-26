#include <bits/stdc++.h>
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

    int n;
    cin >> n;

    int occ[21]{};
    ll res = 0;
    while (n--)
    {
        int nr;
        cin >> nr;

        res += occ[-nr + 10];
        ++occ[nr + 10];
    }

    cout << res;
}
