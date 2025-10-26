#include <iostream>
typedef unsigned big_nr[5000];
unsigned n;  // 0 <= n <= 1000
big_nr x;


// Note: the result is stored in 'x'.
void multiply(big_nr x, unsigned y)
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


// Function that calculates the factorial of a number 'q';
// can also include / calculate for numbers higher than 2^64 - 1.
void big_factorial(unsigned q)
{
    x[0] = x[1] = 1;
    for (unsigned i = 1; i <= q; ++i)
    {
        multiply(x, i);
    }
}


int main()
{
    std::cin >> n;
    // Calculating the factorial.
    big_factorial(n);
    // Displaying the result.
    for (unsigned i = x[0]; i >= 1; --i)
    {
        std::cout << x[i];
    }
    return 0;
}


// ID: #534.