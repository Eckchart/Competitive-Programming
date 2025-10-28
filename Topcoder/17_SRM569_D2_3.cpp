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
const int M = 1e9 + 9;


class MegaFactorialDiv2
{
public:
    int countDivisors(int N, int K)
    {
        // base_f[K][N] = f(x = 1, N, K) (where 'f' is the function described in the editorial).
        vector<vector<int>> base_f(K + 1, vector<int>(N + 1));
        base_f[0][1] = 1;
        for (int k = 1; k <= K; ++k)
        {
            for (int n = 1; n <= N; ++n)
            {
                if ((base_f[k][n] = base_f[k - 1][n] + base_f[k][n - 1]) >= M)
                {
                    base_f[k][n] -= M;
                }
            }
        }

        auto f = [&](const int x) -> ll
        {
            return base_f[K][N - x + 1];
        };

        vector<int> primes{2};
        auto eratosthenes = [&](const int MAX_NR) -> void
        {
            vector<bool> is_prime(MAX_NR + 1, true);
            is_prime[0] = is_prime[1] = false;
            for (int j = 4; j <= MAX_NR; j += 2)
            {
                is_prime[j] = false;
            }
            int i = 3;
            for (; i * i <= MAX_NR; i += 2)
            {
                if (is_prime[i])
                {
                    primes.emplace_back(i);
                    for (int j = i * i; j <= MAX_NR; j += i)
                    {
                        is_prime[j] = false;
                    }
                }
            }
            for (i += !(i % 2); i <= MAX_NR; i += 2)
            {
                if (is_prime[i])
                {
                    primes.emplace_back(i);
                }
            }
        };

        map<int, ll> exps;
        auto calc = [&](int nr) -> void
        {
            const int aux_nr = nr;
            for (const int prime : primes)
            {
                if (prime * prime > nr)
                {
                    break;
                }

                int exp{};
                while (nr % prime == 0)
                {
                    nr /= prime;
                    ++exp;
                }
                if (exp)
                {
                    exps[prime] = (exps[prime] + exp * f(aux_nr)) % M;
                }
            }
            if (nr ^ 1)
            {
                exps[nr] = (exps[nr] + 1 * f(aux_nr)) % M;
            }
        };

        eratosthenes(sqrt(N));
        for (int nr = 1; nr <= N; ++nr)
        {
            calc(nr);
        }
        return accumulate(begin(exps), end(exps), 1ll, [](const ll acc, const pair<int, ll> &prime)
                          { return (acc * (prime.second + 1)) % M; });
    }
};
