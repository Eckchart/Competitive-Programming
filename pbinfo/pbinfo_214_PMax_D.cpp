#include <iostream>
#include <math.h>
/* 1 <= n <= 1.000;
 * 1 <= nr < 1.000.000.000.
 */
unsigned n;
unsigned long nr;
// the maximum number of digits the highest number could have with
// these parameters is about 10^5, in fact, but we're more sure this
// many digits (i.e. elements).
typedef unsigned big_nr[20000];
big_nr a;


void reduce_prime_factors(unsigned long &q)
{
    while (q / 4.0 == floor(q / 4.0))
    {
        q /= 2;
    }
    unsigned long divisor = 3;
    while (q > 1)
    {
        while (q / ((double) divisor * divisor) ==
               floor(q / ((double) divisor * divisor)))
        {
            q /= divisor;
        }
        divisor += 2;
        if (divisor * divisor > q)
        {
            // We don't really care if our initial number has
            // got ONE prime factor greater than its square root,
            // since it is only ONE, which is what we want.
            break;
        }
    }
}


void multiply(big_nr x, unsigned long y)
{
    unsigned t = 0;
    for (unsigned i = 1; i <= x[0]; ++i, t /= 10)
    {
        t += x[i] * y;
        x[i] = t % 10;
    }
    while (t != 0)
    {
        x[++x[0]] = t % 10;
        t /= 10;
    }
}


inline void initialise()
{
    a[0] = a[1] = 1;
}


int main()
{
    std::cin >> n;
    initialise();
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> nr;
        reduce_prime_factors(nr);
        multiply(a, nr);
    }
    for (unsigned i = a[0]; i >= 1; --i)
    {
        std::cout << a[i];
    }
    return 0;
}


// ID: #1840.