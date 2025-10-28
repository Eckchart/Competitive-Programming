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
const int TOTIENT_PREF_BOUND = 1e6;
vector<ll> pref_phi;
map<int, ll> cache;


vector<ll> get_totient(const int bound)
{
    vector<ll> pref_phi(bound + 1);
    iota(begin(pref_phi), end(pref_phi), 0);
    for (int i = 2; i <= bound; ++i)
    {
        if (pref_phi[i] == i)
        {
            for (int j = i; j <= bound; j += i)
            {
                pref_phi[j] -= pref_phi[j] / i;
            }
        }
        pref_phi[i] += pref_phi[i - 1];
    }
    return pref_phi;
}


inline ll F(const ll P)
{
    return (P * (P - 1)) / 2;
}


inline int get_cnt_range(const int left, const int right)
{
    return right - left + 1;
}


inline int get_next_divisor(const int P, const int quotient)
{
    return P / quotient + 1;
}


ll R(const int P)
{
    if (P == 1)
    {
        return 0;
    }
    if (P <= TOTIENT_PREF_BOUND)
    {
        return pref_phi[P] - 1;
    }
    if (cache.count(P))
    {
        return cache.find(P)->second;
    }

    ll res{F(P)};
    for (int cur_divisor = 2, cur_quotient = P / cur_divisor; 2 * cur_divisor <= P; cur_quotient = P / (cur_divisor = get_next_divisor(P, cur_quotient)))
    {
        res -= get_cnt_range(P / (cur_quotient + 1) + 1, P / cur_quotient) * R(P / cur_divisor);
    }

    return cache[P] = res;
}


int main()
{
    ifstream cin("cntgcd.in");
    ofstream cout("cntgcd.out");

    int N, D;
    cin >> N >> D;

    pref_phi = get_totient(TOTIENT_PREF_BOUND);

    cout << R(N / D) + 1;
}
