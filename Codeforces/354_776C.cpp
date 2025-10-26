#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const ll MAX_TOT_ABS_SUM = 1e14;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    ll cur_pow_of_k = 1;
    vector<ll> pows_of_k;
    pows_of_k.reserve(47);
    if (abs(k) != 1)
    {
        while (abs(cur_pow_of_k) <= MAX_TOT_ABS_SUM)
        {
            pows_of_k.emplace_back(cur_pow_of_k);
            cur_pow_of_k *= k;
        }
    }
    else
    {
        pows_of_k.emplace_back(1);
        if (k == -1)
        {
            pows_of_k.emplace_back(-1);
        }
    }
    map<ll, int> occ;
    ll ans = 0, cur_pref = 0;
    for (const int nr : nrs)
    {
        ++occ[cur_pref];
        cur_pref += nr;
        for (const ll k_pow : pows_of_k)
        {
            if (occ.count(cur_pref - k_pow))
            {
                ans += occ[cur_pref - k_pow];
            }
        }
    }

    cout << ans;
}
