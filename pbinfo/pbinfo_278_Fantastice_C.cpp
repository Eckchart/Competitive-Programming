#include <fstream>
#include <math.h>
typedef unsigned long UL;
const UL MAX_NR = 1000000;
UL n, nr;  // 1 <= n, nr <= 10^6
UL nr_fantastic_nrs = 0;
bool sieve[MAX_NR + 1];


// Checks if a number is a perfect square.
inline bool is_perf_sq(UL& a)
{
    return sqrt(a) == floor(sqrt(a));
}


void eratosthenes()
{
    // apparently if you this leave out, you get 15 points
    // and 100 by just adding this line ;d
    sieve[1] = 1;

    for (UL i = 2; i * i <= MAX_NR; ++i)
    {
        if (sieve[i] == 0)
        {
            for (UL j = i; j <= MAX_NR / i; ++j)
            {
                sieve[i * j] = 1;
            }
        }
    }
}


// Returns the number of divisors of a number 'a'.
UL nr_divs(UL a)
{
    UL final_nr = 1, cur_nr_exps = 0;
    if ((a & 1) == 0)
    {
        while ((a & 1) == 0)
        {
            a >>= 1;
            ++cur_nr_exps;
        }
        final_nr *= ++cur_nr_exps;
        cur_nr_exps = 0;  // Resetting.
    }

    for (UL i = 3; i * i <= a; i += 2)
    {
        if (sieve[i] == 0 && a % i == 0)
        {
            while (a % i == 0)
            {
                a /= i;
                ++cur_nr_exps;
            }
            final_nr *= ++cur_nr_exps;
            cur_nr_exps = 0;
        }
    }
    if (a > 1)
    {
        final_nr <<= 1;
    }
    return final_nr;
}


int main()
{
    eratosthenes();
    
    std::ifstream fisierIN("fantastice.in");
    fisierIN >> n;
    for (UL i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        if (sieve[nr] == 0)
        {
            ++nr_fantastic_nrs;
        }
        else if (is_perf_sq(nr) && sieve[nr_divs(nr)] == 0)
        {
            ++nr_fantastic_nrs;
        }
    }

    std::ofstream fisierOUT("fantastice.out");
    fisierOUT << nr_fantastic_nrs;
}

// Note1: All primes have a prime number of divisors, since they
// all have 2 divisors, which is prime; *ONLY* perfect squares have
// an odd number of divisors, so we should just search for those which
// have a prime number of divisors as well (the rest of the numbers
// all have an even number of divisors, and so there's no reason
// to calculate their number of divisors); proof that a number n
// has an odd number of divisors iff n is a perfect square:
// https://math.stackexchange.com/questions/906159

// Note2: If you have a function f(int& p) (p being a variable
// passed by reference in the function) and you write something like
// 'std::cout << p << " " << f(p)', then that will first enter the
// function, and *change* the value of p *if* it's changed in the
// function, and only after that show the value of 'p', the value
// being changed if it was changed in the function, and f(p) (if
// it returns/displays anything).


// ID: #1931.