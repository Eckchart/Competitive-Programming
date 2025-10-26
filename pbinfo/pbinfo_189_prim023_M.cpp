#include <fstream>
/* 1 <= n <= 5.000;
 * 1 <= nr < 1.000.000.000.
 */
typedef unsigned short def;
typedef def big_nr[1506];
unsigned n;
unsigned nr, prime_nrs, nr_ones;
big_nr res, a;
big_nr z;


bool is_prime(unsigned q)
{
    if (q == 2 || q == 3)
    {
        return true;
    }
    if (q % 2 == 0 || q % 3 == 0 || q < 2)
    {
        return false;
    }
    if (q < 10)
    {
        return true;
    }
    unsigned i = 5;
    for (; i * i <= q && q % i != 0 && q % (i + 2) != 0; i += 6);
    if (i * i <= q)
    {
        return false;
    }
    return true;
}


void multiply(big_nr x, unsigned y)
{
    def t = 0;
    for (def i = 1; i <= x[0]; ++i, t /= 10)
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


void Multiply(big_nr x, big_nr y)
{
    def t = 0;
    z[0] = x[0] + y[0] - 1;
    // why doesn't `memset(z, 0, sizeof z)` work here?
    // (probably just weird stuff you can't really control,,>)
    for (def i = 1; i <= x[0] + y[0]; ++i)
    {
        z[i] = 0;
    }
    for (def i = 1; i <= x[0]; ++i)
    {
        for (def j = 1; j <= y[0]; ++j)
        {
            z[i + j - 1] += x[i] * y[j];
        }
    }
    for (def i = 1; i <= z[0]; ++i)
    {
        t += z[i];
        z[i] = t % 10;
        t /= 10;
    }
    if (t != 0)
    {
        z[++z[0]] = t;
    }
    for (def i = 0; i <= z[0]; ++i)
    {
        x[i] = z[i];
    }
}


// Do 2 ^ nr_ones, store the result in 'res[]'.
// Fast exponentiation for big numbers?
void fast_exp()
{
    while (nr_ones != 0)
    {
        if ((nr_ones & 1) == 1)
        {
            Multiply(res, a);
        }
        Multiply(a, a);
        nr_ones >>= 1;
    }
}


inline void initialise()
{
    res[0] = res[1] = a[0] = 1;
    a[1] = 2;
}


int main()
{
    initialise();
    std::ifstream fisierIN("prim023.in");
    fisierIN >> n;
    for (def i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        if (is_prime(nr))
        {
            ++prime_nrs;
        }
        else if (nr == 1)
        {
            ++nr_ones;
        }
    }
    fisierIN.close();

    // (Kind of) a special case.
    if (prime_nrs == 0)
    {
        std::ofstream fisierOUT("prim023.out");
        fisierOUT << 0;
        fisierOUT.close();
        return 0;
    }
    else if (nr_ones == 0)
    {
        std::ofstream fisierOUT("prim023.out");
        fisierOUT << prime_nrs;
        fisierOUT.close();
        return 0;
    }

    // else if no special case taking place:
    fast_exp();
    multiply(res, prime_nrs);

    std::ofstream fisierOUT("prim023.out");
    for (def i = res[0]; i >= 1; --i)
    {
        fisierOUT << res[i];
    }
    fisierOUT.close();
    return 0;
}


// Once again, observe the astounding difference between
// using unsigned long long and unsigned / unsigned short.

// Or maybe there's just an exponentially faster way.

// Question: would it be (way) faster if we worked
// in a base like 10^6 or 10^9 instead ?¿

// ID: #2330.