#include <iostream>
#include <cmath>
#include <bitset>
using namespace std;
const int MAX_INTERVAL = 1e6;
// nr_semiprimes[x] = number of semiprimes in the interval [1, x].
int nr_semiprimes[MAX_INTERVAL + 1];
bitset<MAX_INTERVAL + 1> is_prime;


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;

    for (int j = 4; j <= MAX_INTERVAL; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= MAX_INTERVAL; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= MAX_INTERVAL; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }
}


void precalc_nr_semiprimes()
{
    auto is_semiprime = [](int nr)
    {
        // Check if the number is a perfect square with 3 divisors with its only
        // nontrivial divisor a prime (i.e. check if the number is a product of two
        // same primes, in which case it has 3, not 4, divisors).
        double aux = sqrt(nr);
        if (aux == floor(sqrt(nr)))
        {
            if (is_prime[aux] == 0)
            {
                return true;
            }
            return false;
        }
        
        int res_nr_divs = 1, cur_exp = 0;
        if (nr % 2 == 0)
        {
            while (nr % 2 == 0)
            {
                nr /= 2;
                if (++cur_exp > 2)
                {
                    return false;
                }
            }
            res_nr_divs *= cur_exp + 1;
            cur_exp = 0;
        }

        for (int prime_fac = 3; prime_fac * prime_fac <= nr; prime_fac += 2)
        {
            if (nr % prime_fac == 0)
            {
                while (nr % prime_fac == 0)
                {
                    nr /= prime_fac;
                    if (++cur_exp > 2)
                    {
                        return false;
                    }
                }
                res_nr_divs *= cur_exp + 1;
                cur_exp = 0;
            }
        }

        if (nr > 1)
        {
            res_nr_divs *= 2;
        }

        return res_nr_divs == 4;
    };

    for (int b = 2; b <= MAX_INTERVAL; ++b)
    {
        // Not hard to see a prime isn't (also) a semiprime,
        // so we never check for those.
        if (is_prime[b] == 1)
        {
            if (is_semiprime(b))
            {
                nr_semiprimes[b] = nr_semiprimes[b - 1] + 1;
            }
            else
            {
                nr_semiprimes[b] = nr_semiprimes[b - 1];
            }
        }
        else
        {
            nr_semiprimes[b] = nr_semiprimes[b - 1];
        }
    }
}


int main()
{
    eratosthenes();
    precalc_nr_semiprimes();
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int a, b;
        cin >> a >> b;

        cout << nr_semiprimes[b] - nr_semiprimes[a - 1] << " ";
    }
}


// ID: #2325.
