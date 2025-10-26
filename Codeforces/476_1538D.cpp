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
const int BOUND = 31622;
vector<int> primes{2};
bitset<BOUND + 1> is_prime = move(bitset<BOUND + 1>().set());


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;

    for (int j = 4; j <= BOUND; j += 2)
    {
        is_prime[j] = false;
    }

    int i;
    for (i = 3; i * i <= BOUND; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
            for (int j = i * i; j <= BOUND; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (i += !(i % 2); i <= BOUND; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
        }
    }
}


// Returns the TOTAL number of prime factors of number 'a'.
int get_nr_pf(int a)
{
    int res{};
    for (const int prime : primes)
    {
        if (prime * prime > a)
        {
            break;
        }
        int exp{};
        while (a % prime == 0)
        {
            ++exp;
            a /= prime;
        }
        res += exp;
    }
    res += a != 1;

    return res;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    eratosthenes();

    int t;
    cin >> t;

    while (t--)
    {
        int a, b, k;
        cin >> a >> b >> k;
        if (a > b)
        {
            swap(a, b);
        }

        const int nr_pf1 = get_nr_pf(a);
        const int nr_pf2 = get_nr_pf(b);
        int min_nr_moves;
        if (b % a == 0 && b != a)
        {
            min_nr_moves = 1;
        }
        else
        {
            min_nr_moves = 2;
        }

        cout << (min_nr_moves <= k && k <= nr_pf1 + nr_pf2 ? "YeS\n" : "nO\n");
    }
}
