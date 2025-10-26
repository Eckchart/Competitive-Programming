#include <fstream>
/* 1 <= p <= 2;
 * 1 <= n < 1.000.000;
 * 2 <= nr <= 1.000.000.
 */
int p;
unsigned long n, k, nr;
unsigned long long S = 0;


unsigned long kth_prime_factor(unsigned long n)
{
    unsigned long nr_prime = 0;
    if (n % 2 == 0)
    {
        if (++nr_prime == k)
        {
            return 2;
        }
        while (n % 2 == 0)
        {
            n /= 2;
        }
    }
    unsigned long divisor = 3;
    while (n > 1)
    {
        if (n % divisor == 0)
        {
            if (++nr_prime == k)
            {
                return divisor;
            }
            while (n % divisor == 0)
            {
                n /= divisor;
            }
        }
        divisor += 2;
        if (divisor * divisor > n)
        {
            if (n > 1)
            {
                return n;
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("cufar.in");
    fisierIN >> p >> n;
    if (p == 1)
    {
        fisierIN >> nr >> k;
        fisierIN.close();
        std::ofstream fisierOUT("cufar.out");
        fisierOUT << kth_prime_factor(nr);
        fisierOUT.close();
    }
    else
    {
        for (unsigned long i = 0; i < n; ++i)
        {
            fisierIN >> nr >> k;
            S += kth_prime_factor(nr);
        }
        fisierIN.close();

        std::ofstream fisierOUT("cufar.out");
        fisierOUT << S;
        fisierOUT.close();
    }
    return 0;
}


// ID: #2433.