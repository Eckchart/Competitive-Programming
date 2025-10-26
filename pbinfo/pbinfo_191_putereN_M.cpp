#include <iostream>
#include <math.h>
typedef unsigned big_nr[3005];
unsigned q, n;
big_nr p;


// initialise our big number; 1 at first, since 1 is the
// neutral element of the multiplication operation (otherwise
// if we had initialised it with the (initial) value of 'x', we
// would have had to do the multiplication n - 1 times instead of
// n times, since basically we already had multiplied our big number
// by x one time (i.e. we already did 1 * x, but here we only have 1
// as our starting value (and therefore not 1 * x))).
// It's probably simpler this way.
void initialise(unsigned m)
{
    p[0] = p[1] = 1;
}


// multiply a big number ('p') and a small one
void multiply(unsigned y)
{
    unsigned t = 0;
    for (unsigned i = 1; i <= p[0]; ++i, t /= 10)
    {
        t += p[i] * y;
        p[i] = t % 10;
    }
    while (t != 0)
    {
        p[++p[0]] = t % 10;
        t /= 10;
    }
}


int main()
{
    std::cin >> q >> n;
    // initialise the big number (only contains 1 at first)
    initialise(q);
    // multiply 'x' by 'q', 'n' amount of times
    for (unsigned i = 0; i < n; ++i)
    {
        multiply(q);
    }
    // display the result
    for (unsigned i = p[0]; i >= 1; --i)
    {
        std::cout << p[i];
    }
    return 0;
}


// ID: #312.