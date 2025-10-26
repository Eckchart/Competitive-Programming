#include <fstream>
typedef unsigned long UL;
constexpr UL MAX_NR = 1000000; 
/* 1 <= n <= 1.000.000;
 * 1 <= nr < 1.000.000.
 */
UL n;
UL nr, nr_primes = 0;
bool sieve[MAX_NR + 1];


void eratosthenes()
{
    sieve[1] = 1;  // need this for this problem
    
    for (UL i = 2; i * i <= MAX_NR; ++i)
    {
        if (sieve[i] == 0)
        {
            for (UL j = 2; j <= MAX_NR / i; ++j)
            {
                sieve[i * j] = 1;
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("eratostene.in");
    fisierIN >> n;
    eratosthenes();

    for (UL i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        if (sieve[nr] == 0)
        {
            ++nr_primes;
        }
    }
    std::ofstream fisierOUT("eratostene.out");
    fisierOUT << nr_primes;
}


// ID: #303.