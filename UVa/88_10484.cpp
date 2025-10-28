#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_NR = 46340, MAX_N = 1e2;  // = floor(sqrt(2^31 - 1))
bitset<MAX_NR + 1> is_prime = move(bitset<MAX_NR + 1>().set());
vector<int> primes = {2};
vector<vector<int>> fact_fac(MAX_N + 1, vector<int>(100));


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;
    for (int j = 4; j <= MAX_NR; j += 2)
    {
        is_prime[j] = false;
    }

    int i;
    for (i = 3; i * i <= MAX_NR; i += 2)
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
}


void precalc_fact_fac()
{
    for (int N = 2; N <= MAX_N; ++N)
    {
        auto &cur_fac = fact_fac[N];

        for (const int &prime : primes)
        {
            if (prime > N)
            {
                break;
            }

            int prime_exp = 0, cur_pow;
            for (cur_pow = prime; cur_pow <= N; prime_exp += N / cur_pow, cur_pow *= prime)
                ;
            cur_fac[prime] = prime_exp;
        }
    }
}


vector<pii> get_prime_fac(int D)
{
    vector<pii> prime_fac;
    for (const int &prime : primes)
    {
        if (prime * prime > D)
        {
            break;
        }

        int cur_pow = 0;
        while (D % prime == 0)
        {
            D /= prime;
            ++cur_pow;
        }
        if (cur_pow)
        {
            prime_fac.push_back({prime, cur_pow});
        }
    }
    if (D > 1)
    {
        prime_fac.push_back({D, 1});
    }

    return prime_fac;
}


int main()
{
    eratosthenes();
    precalc_fact_fac();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N, D;
    while (cin >> N >> D, D)
    {
        vector<pii> prime_fac_D(get_prime_fac(D));

        LL res = 1;
        unordered_set<int> primes_in_D_prime_fac;
        primes_in_D_prime_fac.reserve(4 * log2(D));
        primes_in_D_prime_fac.max_load_factor(0.25);
        for (const auto &prime : prime_fac_D)
        {
            if (prime.first > N)
            {
                res = -1;
                break;
            }
            const int fact_exp = fact_fac[N][prime.first];

            if (prime.second > fact_exp)
            {
                res = -1;
                break;
            }
            res *= fact_exp - prime.second + 1;
            primes_in_D_prime_fac.emplace(prime.first);
        }
        if (res == -1)
        {
            cout << "0\n";
            continue;
        }

        for (const int &prime : primes)
        {
            if (prime > N)
            {
                break;
            }
            if (primes_in_D_prime_fac.find(prime) != end(primes_in_D_prime_fac))
            {
                continue;
            }

            res *= fact_fac[N][prime] + 1;
        }

        cout << res << '\n';
    }
}
