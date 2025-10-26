#include <iostream>
#include <math.h>
unsigned long n;  // 1 <= n <= 2.000.000.000
unsigned long nr_even_digits = 0;
unsigned short nr_digits;


unsigned long long factorial(unsigned long q)
{
    unsigned long res = 1;
    for (unsigned long i = 1; i <= q; ++i)
    {
        res *= i;
    }
    return res;
}


int main()
{
    std::cin >> n;
    nr_digits = log10(n) + 1;
    for (unsigned long q = n; q != 0; q /= 10)
    {
        if ((q % 10) % 2 == 0)
        {
            ++nr_even_digits;
        }
    }
    std::cout << factorial(nr_digits - 1) * nr_even_digits;
    return 0;
}

// So, as you know what the formula says, consider this:
// The example case: n = 324.
// The PERMUTATIONS (i.e. IRRESPECTIVE of the problem's conditions)
// of it are: 324, 342, 234, 243, 432, 423.
// And this time, respecting the problem's conditions, we get:
// 324, 342, 234, 432.
// Now, the very satisfying punchline (at least for me): notice how
// 423 and 243 do *not* respect the conditions; however, if we
// reverse those numbers, we get 324 and 342, respectively, i.e.
// the first two numbers that we'd written which respect the conditions,
// and it is really not hard to see that will always be the case, if
// you think about it a little bit, ERGO the answer of 'nr_of_even_digits *
// (nr_of_digits - 1)!'.

// Note that (it says) the digits are nonzero!


// ID: #2215.
