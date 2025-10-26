#include <fstream>
/* 0 < n < 5.000;
 * m = 2, 3, 4;
 * 0 < factor < 30.001.
 */
unsigned short n, m;
unsigned long exps[30001];
unsigned max_nr = 0; 


void prime_factors(unsigned& q)
{
    if (q % 2 == 0)
    {
        while (q % 2 == 0)
        {
            q /= 2;
            ++exps[2];
        }
        if (2 > max_nr)
        {
            max_nr = 2;
        }
    }

    for (unsigned p = 3; p * p <= q; p += 2)
    {
        if (q % p == 0)
        {
            while (q % p == 0)
            {
                q /= p;
                ++exps[p];
            }
            if (p > max_nr)
            {
                max_nr = p;
            }
        }
    }
    if (q > 1)
    {
        if (q > max_nr)
        {
            max_nr = q;
        }
        // and not 'exps[q] = 1' :)
        ++exps[q];
    }
}


int main()
{
    std::ifstream fisierIN("exp.in");
    fisierIN >> m >> n;
    unsigned nr;
    for (unsigned short i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        prime_factors(nr);
    }

    bool ok = true;
    for (unsigned nr = 2; nr <= max_nr; ++nr)
    {
        if (exps[nr] >= 1 && exps[nr] % m != 0)
        {
            std::ofstream fisierOUT("exp.out");
            fisierOUT << 0;
            ok = false;
            break;
        }
    }
    if (ok)
    {
        std::ofstream fisierOUT("exp.out");
        fisierOUT << "1\n";
        for (unsigned nr = 2; nr <= max_nr; ++nr)
        {
            if (exps[nr] >= 1)
            {
                fisierOUT << nr << " " << exps[nr] / m << "\n";
            }
        }
    }
}

// Note: Sieve of Eratosthenes (quite obviously) not required,
// even if it is used in the official solution / the official solution
// makes use of it.


// ID: #2141.