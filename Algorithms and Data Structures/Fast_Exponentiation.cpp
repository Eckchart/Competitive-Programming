#include <iostream>


unsigned fast_exponentiation(unsigned a, unsigned b)
{
    unsigned answer = 1;
    while (b != 0)
    {
        // i.e. if b % 2 != 0 or if b is odd.
        // Note: '!=' has higher precedence than '&',
        // so we need to put it in parentheses.
        if ((b & 1) != 0)
        {
            answer *= a;
        }
        a *= a;
        // i.e b = b / 2 (i.e. b = floor(b / 2))
        b >>= 1;  // b = b >> 1
    }
    return answer;
}


// FAST EXPONENTIATION FOR BIG NUMBERS:
typedef unsigned short big_nr[1000];


void Multiply(big_nr x, big_nr y)
{
    int t = 0;
    big_nr z;
    z[0] = x[0] + y[0] - 1;
    for (unsigned i = 1; i <= x[0] + y[0]; ++i)
    {
        z[i] = 0;
    }
    for (unsigned i = 1; i <= x[0]; ++i)
    {
        for (unsigned j = 1; j <= y[0]; ++j)
        {
            z[i + j - 1] += x[i] * y[j];
        }
    }
    for (unsigned i = 1; i <= z[0]; ++i, t /= 10)
    {
        t += z[i];
        z[i] = t % 10;
    }
    if (t != 0)
    {
        z[++z[0]] = t;
    }
    for (unsigned i = 0; i <= z[0]; ++i)
    {
        x[i] = z[i];
    }
}


unsigned divide(big_nr x, unsigned n = 2)
{
    unsigned r = 0;
    for (unsigned i = x[0]; i >= 1; --i)
    {
        r = 10 * r + x[i];
        x[i] = r / n;
        r %= n;
    }
    // In order to not have any insignificant zeroes.
    for (; x[x[0]] == 0 && x[0] > 1; --x[0]);
    return r;
}


/**
 * @param storage: 'big_nr' variable where we store a^b;
 * @param a: the base;
 * @param b: the power.
 */
void fast_exponentiation(big_nr a, big_nr b, big_nr storage)
{
    // Second condition necessary for cases like:
    // b[0] = 2, b[1] = 0, b[2] = 4.
    while (b[1] != 0 || b[0] > 1)
    {
        if ((b[1] & 1) != 0)
        {
            Multiply(storage, a);
        }
        Multiply(a, a);
        // the divisor of this (i.e. the parameter 'n') is 2 by
        // default since we always divide 'b' by 2.
        divide(b);
    }
}
