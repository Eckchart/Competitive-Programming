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


inline int my_mod(const int a, const int m = 3)
{
    return (a % m + m) % m;
}


int main()
{
    ifstream cin("3secv.in");
    ofstream cout("3secv.out");

    int n, r;
    cin >> n >> r;

    int cur_pref{}, occ[3]{1};
        /* assert(occ[0] == 1 && occ[1] == 0 && occ[2] == 0); */
    ll res{};
    while (n--)
    {
        int nr;
        cin >> nr;

        res += occ[my_mod((cur_pref = my_mod(cur_pref + nr)) - r)];
        ++occ[cur_pref];
    }

    cout << res;
}
