#include <iostream>
constexpr unsigned long base = 1000000;
typedef unsigned long big_nr[50000];
unsigned long n, sum = 0;  // 1 <= n <= 100.000
// 'res' -> result
big_nr res;


// it doesn't matter if we missed a few zeroes,
// since we only need the digit sum of the
// number, and not to display it, to which
// the zeroes are insignificant.

// Note: Read bottom.
inline void multiply(big_nr x, unsigned long y)
{
    unsigned long t = 0;
    for (unsigned i = 1; i <= x[0]; ++i, t /= base)
    {
        t += x[i] * y;
        x[i] = t % base;
    }
    while (t != 0)
    {
        x[++x[0]] = t % base;
        t /= base;
    }
}

int main()
{
    std::cin >> n;
    // Initialisations.
    res[0] = res[1] = 1;
    for (unsigned long i = 0; i < n; ++i)
    {
        multiply(res, 2);
    }
    for (unsigned long i = res[0]; i >= 1; --i)
    {
        unsigned long cur_nr = res[i];
        while (cur_nr != 0)
        {
            sum += cur_nr % 10;
            cur_nr /= 10;
        }
    }
    std::cout << sum;
    return 0;
}

// By the way, it probably wouldn't be a bad idea
// to try to work with big numbers in bases higher
// than 10 (and multiples of 10) and to actually
// show the result (i.e. the entire number) correctly,
// in order for you to get a bit more acquainted with them...


// ID: #1298.