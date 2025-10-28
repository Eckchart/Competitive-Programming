#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("suman.in");
ofstream cout("suman.out");
#endif
int N, K;
vector<int> v;
ll res;


inline ll gcd(ll a, ll b)
{
    while (b)
    {
        const ll aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


void back(const int idx, const ll cur_lcm, const int subset_size)
{
    if (cur_lcm > N)
    {
        return;
    }
    if (idx == K)
    {
        if (subset_size == 0)
        {
            return;
        }
        if (subset_size & 1)
        {
            res += cur_lcm * ((N / cur_lcm) * (N / cur_lcm + 1)) / 2;
        }
        else
        {
            res -= cur_lcm * ((N / cur_lcm) * (N / cur_lcm + 1)) / 2;
        }
        return;
    }

    // Take cur. elem.
    back(idx + 1, (cur_lcm * v[idx]) / gcd(cur_lcm, v[idx]), subset_size + 1);

    // Don't take cur. elem.
    back(idx + 1, cur_lcm, subset_size);
}


int main()
{
    ::cin >> N >> K;
    v.resize(K);
    for (auto &nr : v)
    {
        ::cin >> nr;
    }
    back(0, 1, 0);
    ::cout << res;
}
