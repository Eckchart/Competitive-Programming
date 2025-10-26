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
ifstream cin("qtsume.in");
ofstream cout("qtsume.out");


int main()
{
    int n;
    ::cin >> n;

    vector<ll> pref(n + 1), pref2(n + 1);
    vector<int> nrs(n);
    for (auto &nr : nrs)
    {
        ::cin >> nr;
    }
    for (int i = 1; i <= n; ++i)
    {
        pref[i] = pref[i - 1] + nrs[i - 1];
        pref2[i] = pref2[i - 1] + (ll)i * nrs[i - 1];
    }

    int Q;
    ::cin >> Q;
    while (Q--)
    {
        int left, right;
        ::cin >> left >> right;

        ::cout << pref2[right] - pref2[left - 1] - (left - 1) * (pref[right] - pref[left - 1]) << "\n";
    }
}
