#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int M = (4999 << 2) + 1;


int main()
{
    ifstream cin("cifru.in");
    ofstream cout("cifru.out");

    int N, K;
    cin >> N >> K;

    // Contains divisors of K, less-than-or-equal to N.
    vector<int> divs_k;
    for (int div = 1; div <= N; ++div)
    {
        if (K % div == 0)
        {
            divs_k.emplace_back(div);
        }
    }

    auto mod = [&](const int a) -> int
    {
        return (a % M + M) % M;
    };

    auto precalc_mod_inverse = [&](vector<int> &mod_inverse) -> void
    {
        mod_inverse[1] = 1;
        for (int nr = 2; nr <= N; ++nr)
        {
            mod_inverse[nr] = mod(-(M / nr) * mod_inverse[M % nr]);
        }
    };

    auto precalc_arrangements = [&](vector<vector<int>> &A, vector<int> &mod_inverse) -> void
    {
        A[0][0] = 1;
        for (int n = 1; n < N; ++n)
        {
            for (int k = 0; k <= n - 1; ++k)
            {
                A[n][k] = mod(A[n - 1][k] * mod(n * mod_inverse[n - k]));
            }
            A[n][n] = A[n][n - 1];
        }
    };

    // A[x][y] = arrangements of 'x' choose 'y' modulo M = 19.997.
    vector<vector<int>> A(N, vector<int>(N));
    vector<int> mod_inverse(N + 1);
    precalc_mod_inverse(mod_inverse);
    precalc_arrangements(A, mod_inverse);

    vector<int> f(N + 1);
    f[0] = 1;
    for (int i = 1; i <= N; ++i)
    {
        for (const int div : divs_k)
        {
            if (div > i)
            {
                break;
            }

            f[i] = mod(f[i] + mod(A[i - 1][div - 1] * f[i - div]));
        }
    }

    cout << f[N];
}
