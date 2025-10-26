#include <fstream>
#include <cmath>
typedef unsigned short US;
typedef unsigned U;
typedef unsigned long UL;
// 31622 = sqrt(10^9); didn't let me do
// MAX_NR = sqrt(1000000000) instead.
const UL MAX_NR = 31622;
UL n;  // 1 <= n <= 1.000.000.000
bool sieve[MAX_NR + 1];


UL my_pow(UL a, UL b)
{
    UL res = 1;
    for (US i = 1; i <= b; ++i, res *= a);
    return res;
}


void eratosthenes()
{
    sieve[0] = sieve[1] = 1;
    for (U i = 2; i * i <= MAX_NR; ++i)
    {
        if (sieve[i] == 0)
        {
            for (U j = i; j <= MAX_NR / i; ++j)
            {
                sieve[i * j] = 1;
            }
        }
    }
}


UL calc_req(UL& nr)
{
    UL nr_nrs = 0;

    // searching for numbers of the form p^2 * q^2, for
    // primes p, q, p != q.
    // we won't get any duplicates or anything, since the numbers (p & q)
    // always increase, q always beginning from p + 1 / p + 2, respectively.

    // eliminating 2::
    for (UL p = 2, q = p + 1; (p * p) * (q * q) <= nr; q += 2)
    {
        if (sieve[q] == 0)
        {
            ++nr_nrs;
        }
    }
    for (UL p = 3; (p * p) * ((p + 1) * (p + 1)) <= nr; p += 2)
    {
        for (UL q = p + 2; (p * p) * (q * q) <= nr; q += 2)
        {
            if (sieve[p] == 0 && sieve[q] == 0)
            {
                ++nr_nrs;
            }
        }
    }

    // searching for numbers of the form t^8, for prime t:

    // eliminating 2::
    if (my_pow(2, 8) <= nr)
    {
        ++nr_nrs;
    }
    for (UL t = 3; my_pow(t, 8) <= nr; t += 2)
    {
        if (sieve[t] == 0)
        {
            ++nr_nrs;
        }
    }
    
    return nr_nrs;
}


int main()
{
    eratosthenes();

    std::ifstream fisierIN("nrdiv9.in");
    fisierIN >> n;

    std::ofstream fisierOUT("nrdiv9.out");
    fisierOUT << calc_req(n);
}


// ID: #3301.