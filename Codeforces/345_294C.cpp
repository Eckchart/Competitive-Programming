#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR_LIGHTS = 1e3, M = 1e9 + 7;
ll fact[MAX_NR_LIGHTS]{1}, pows2[MAX_NR_LIGHTS - 2]{1};


inline ll my_mod(const ll a)
{
    return a % M;
}


void precalc()
{
    for (ll i = 1; i < MAX_NR_LIGHTS; ++i)
    {
        fact[i] = my_mod(fact[i - 1] * i);
    }
    for (int i = 1; i < MAX_NR_LIGHTS - 2; ++i)
    {
        pows2[i] = my_mod(pows2[i - 1] << 1);
    }
}


ll mod_inverse(ll a, int b = M - 2)
{
    ll res = 1;
    while (b)
    {
        if (b & 1)
        {
            res = my_mod(res * a);
        }
        a = my_mod(a * a);
        b >>= 1;
    }
    return res;
}


int main()
{
    precalc();

    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<int> light_indices(m);
    for (int &light_index : light_indices)
    {
        cin >> light_index;
    }
    sort(begin(light_indices), end(light_indices));

    vector<int> diffs(m + 1);
    adjacent_difference(begin(light_indices), end(light_indices), begin(diffs));
    diffs.back() = n - light_indices.back() + 1;

    ll res = 1;
    for (int i = 1; i < m; ++i)
    {
        res = my_mod(res * pows2[diffs[i] - 1 - (diffs[i] > 1)]);
    }
    ll denom_prod = accumulate(begin(diffs), end(diffs), 1ll, [](const ll acc, const int cur_val) -> ll
    {
        return my_mod(acc * fact[cur_val - 1]);
    });
    res = my_mod(my_mod(res * fact[n - m]) * mod_inverse(denom_prod));

    cout << res;
}
