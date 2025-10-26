#include <iostream>
#include <algorithm>  // abs()
/* 1 <= n <= 500.000.000;
 * -2^32 < a, b < 2^32.
 */
long n, a, b;


// Outputs the "generalised Fibonacci series", where the
// first and second terms are given by the problem.
void gen_fib(long p, long q, long r)
{
    // a1 = f1, b1 = f2, by the way
    // (and thus it follows that c = f3).
    long a1 = p, b1 = q, c = p + q;
    if (abs(a1) <= r)
    {
        std::cout << a1 << " ";
    }
    if (abs(b1) <= r)
    {
        std::cout << b1 << " ";
    }
    while (abs(c) <= r)
    {
        std::cout << c << " ";
        a1 = b1;
        b1 = c;
        c = a1 + b1;
    }
}


int main()
{
    std::cin >> a >> b >> n;
    gen_fib(a, b, n);
    return 0;
}


// ID: #424.