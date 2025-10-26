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
const int M = (13091 << 3) + 1;


int main()
{
    ifstream cin("sir2.in");
    ofstream cout("sir2.out");

    int N, M;
    cin >> N >> M;

    auto mod = [](const ll a) -> ll
    {
        return (a % ::M + ::M) % ::M;
    };

    auto mod_inverse = [&](ll a, int b = ::M - 2) -> ll
    {
        ll res = 1;
        while (b)
        {
            if (b & 1)
            {
                res = mod(res * a);
            }
            a = mod(a * a);
            b >>= 1;
        }
        return res;
    };

    auto comb = [&](const int N, const int K) -> ll
    {
        ll res{1};
        for (int i = N; i > N - K; --i)
        {
            res = mod(res * i);
        }
        for (int i = 1; i <= K; ++i)
        {
            res = mod(res * mod_inverse(i));
        }
        return res;
    };

    cout << N - (M - 1) << '\n' << comb(N - 1, N - M);
}
