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
const int MAX_NR = 1e6;
const ll lim = 1e18;
bitset<MAX_NR + 1> is_prime = move(bitset<MAX_NR + 1>{}.set());
vector<int> primes{2};


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;

    for (int j = 4; j <= MAX_NR; j += 2)
    {
        is_prime[j] = false;
    }

    int i = 3;
    for ( ; i * i <= MAX_NR; i += 2)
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


inline ll fast_exp(ll a, int b)
{
    ll res{1};
    while (b)
    {
        if (b & 1)
        {
            if (res > lim / a)
            {
                return lim + 1;
            }
            res *= a;
        }
        if (b > 1 && a > lim / a)
        {
            return lim + 1;
        }
        a *= a;
        b >>= 1;
    }
    return res;
}


bool is_prime_func(const ll nr)
{
    if (nr == 2 || nr == 3)
    {
        return true;
    }
    if (nr % 2 == 0 || nr % 3 == 0 || nr < 2)
    {
        return false;
    }
    for (int i = 5; i * i <= nr; i += 6)
    {
        if (nr % i == 0 || nr % (i + 2) == 0)
        {
            return false;
        }
    }
    return true;
}


int main()
{
    eratosthenes();
    
    ifstream cin("ubercool.in");
    ofstream cout("ubercool.out");

    int T;
    cin >> T;

    while (T--)
    {
        ll X;
        cin >> X;

        if (X >= 1e12)
        {
            bool found_sol{false};
            // Check if 'X' is a square of a prime > 10^6, first.
            for (ll nr = sqrt(X) - 2; (nr - 2) * (nr - 2) <= X; ++nr)
            {
                if (nr * nr == X)
                {
                    found_sol = is_prime_func(nr);
                    break;
                }
            }

            if (found_sol)
            {
                cout << "DA\n";
                continue;
            }
        }

        bool found_sol{false};
        for (int exp = 2; exp <= 59 && !found_sol; ++exp)
        {
            static const int nr_primes = primes.size();
            int left = 0, right = nr_primes - 1, mid;
            while (left <= right)
            {
                mid = (left + right) / 2;

                const ll res = fast_exp(primes[mid], exp);
                if (res == X)
                {
                    found_sol = true;
                    break;
                }
                if (res < X)
                {
                    left = mid + 1;
                }
                else
                {
                    right = mid - 1;
                }
            }
        }

        cout << (found_sol ? "DA\n" : "NU\n");
    }
}
