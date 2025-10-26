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


inline ll comb(const ll N, const int K)
{
    if (K == 2)
    {
        return (N * (N - 1)) / 2;
    }
    return (N * (N - 1) * (N - 2)) / 6;  // K = 3
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, w, X, Y, Z;
    cin >> n >> w >> X >> Y >> Z;

    ll last_nr{w}, occ[5]{};
    ++occ[last_nr % 5];
    while (--n)
    {
        ++occ[(last_nr = (X * last_nr + Y) % Z) % 5];
    }

    ll res{};
    res += comb(occ[0], 3);           // Case '0 0 0'.
    res += occ[0] * occ[1] * occ[4];  // Case '0 1 4'.
    res += occ[0] * occ[2] * occ[3];  // Case '0 2 3'.
    res += comb(occ[1], 2) * occ[3];  // Case '1 1 3'.
    res += occ[1] * comb(occ[2], 2);  // Case '1 2 2'.
    res += occ[2] * comb(occ[4], 2);  // Case '2 4 4'.
    res += comb(occ[3], 2) * occ[4];  // Case '3 3 4'.

    cout << res;
}
