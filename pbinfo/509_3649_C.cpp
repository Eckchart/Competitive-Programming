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
const int M = 1e9 + 7;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;


    auto mod = [&](const ll a) -> ll
    {
        return (a % M + M) % M;
    };

    auto initialise_totient = [&](vector<ll> &totient) -> void
    {
        totient.resize(N + 1);
        iota(begin(totient), end(totient), 0);
        for (int p = 2; p <= N; ++p)
        {
            if (totient[p] == p)
            {
                for (int multiple = p; multiple <= N; multiple += p)
                {
                    totient[multiple] -= totient[multiple] / p;
                }
            }
        }
    };

    auto mod_sq = [&](ll a) -> ll
    {
        a = mod(a);
        return mod(a * a);
    };

    vector<ll> phi;
    initialise_totient(phi);

    ll res{};
    const ll mod_inverse2 = M - (M / 2);
    for (ll K = 3; K <= N; ++K)
    {
        ll cur_res = mod(K * mod(mod_inverse2 * mod_sq((N / K) * (N / K + 1))));
        cur_res = mod(cur_res * mod(mod_inverse2 * mod(phi[K] * K) - 1));
        res = mod(res + cur_res);
    }

    cout << res;
}
