#include <fstream>
typedef unsigned short US;
typedef unsigned long long ULL;
/* 1 <= N <= 50;
 * 1 <= element of array <= 10^13.
 */
US N;
ULL nr;


bool is_prime(ULL a)
{
    if (a == 2 || a == 3)
    {
        return true;
    }
    if (a % 2 == 0 || a % 3 == 0 || a < 2)
    {
        return false;
    }
    ULL i = 5;
    while (i * i <= a)
    {
        if (a % i == 0 || a % (i + 2) == 0)
        {
            return false;
        }
        i += 6;
    }
    return true;
}


US nr_divs(ULL& nr)
{
    US nr_facs = 1, cur_power = 0;
    if (nr % 2 == 0)
    {
        while (nr % 2 == 0)
        {
            nr >>= 1;
            ++cur_power;
        }
        nr_facs *= ++cur_power;
        cur_power = 0;
    }
    for (ULL i = 3; i * i <= nr; i += 2)
    {
        if (nr % i == 0)
        {
            while (nr % i == 0)
            {
                nr /= i;
                ++cur_power;
            }
            nr_facs *= ++cur_power;
            cur_power = 0;
        }
    }
    if (nr > 1)
    {
        nr_facs <<= 1;
    }
    return nr_facs;
}


int main()
{
    std::ifstream fisierIN("nrdiv.in");
    fisierIN >> N;
    std::ofstream fisierOUT("nrdiv.out");
    for (US i = 0; i < N; ++i)
    {
        fisierIN >> nr;
        fisierOUT << nr_divs(nr) << "\n";
    }
}

// So the reason the official solution's... solution works is because,
// since a number can have at most 1 prime factor greater than its square
// root, we can just calculate all the primes up until the higher bound,
// sqrt(10^13), using the sieve of Eratosthenes, and then go through those
// primes (for every number), dividing the number by those primes at every
// step (just like in our 'nr_divs' function); we do not need the primes higher
// than sqrt(10^13), because, if our number will happen to have a prime factor
// greater than its square root, we just have to multiply our variable by 2,
// since we just need the *number* of divisors, not the divisors or prime factors
// themselves.


// ID: #3218.