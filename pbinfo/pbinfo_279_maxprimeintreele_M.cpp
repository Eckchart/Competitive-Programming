#include <fstream>
typedef unsigned long UL;
/* 1 <= number of numbers in the sequence <= 10.000;
 * 2 <= nr <= 999.999.999.
 */
UL nr, final_nr, cur_totient;
long double max_val_ratio = 0;


UL phi(UL n)
{
    UL result = n;
    for (UL i = 2; i * i <= n; ++i)
    {
        if (n % i == 0)
        {
            while (n % i == 0)
            {
                n /= i;
            }
            result -= result / i;
        }
    }

    if (n > 1)
    {
        result -= result / n;
    }
    return result;
}


int main()
{
    std::ifstream fisierIN("maxprimeintreele.in");
    while (fisierIN >> nr)
    {
        cur_totient = phi(nr);
        if ((long double)nr / cur_totient > max_val_ratio)
        {
            final_nr = nr;
            max_val_ratio = (long double)nr / cur_totient;
        }
    }

    std::ofstream fisierOUT("maxprimeintreele.out");
    fisierOUT << final_nr;
}

// Taken from / Inspired by Project Euler :)


// ID: #3289.