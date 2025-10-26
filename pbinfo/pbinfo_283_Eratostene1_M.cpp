#include <fstream>
#include <math.h>
#include <bitset>
typedef unsigned long UL;
const UL limit = 1000000;
const UL sieve_bound = (limit - 1) / 2;
const UL cross_limit = (floor(sqrt(limit)) - 1) / 2;
/* 1 <= n <= 500.000;
 * nr < 1.000.000.
 */
UL n, nr, nr_primes = 0;
// "Each element *generally* occupies only one bit, thus the reduction in memory,
// whereas the explanation for the failure of 'bool sieve[sieve_bound +1]' is in
// the fact that the smallest adressable unit of memory is 1 byte (i.e. *8* bits),
// which means a bool type also occupies 1 byte (along with a char), even if, theoretically,
// it only needs 1 bit to store (things get "messy" when trying to work with < 8 bits, and
// the additional code required to make that work wouldn't be worth it). The solution is really
// just using a bit-field structure, which occupies 1 bit per element."
// More at:
// https://stackoverflow.com/questions/266870;
// https://stackoverflow.com/questions/8014161;
// http://www.cplusplus.com/reference/bitset/bitset/.
std::bitset<sieve_bound + 1> sieve;


void eratosthenes()
{
    // meaning that 2 * 0 + 1 = 1 is not prime.
    sieve[0] = 1;
    
    for (UL i = 1; i <= cross_limit; ++i)
    {
        if (sieve[i] == 0)
        {
            for (UL j = 2 * i * (i + 1); j <= sieve_bound; j += 2 * i + 1)
            {
                sieve[j] = 1;
            }
        }
    }
}


int main()
{
    eratosthenes();
    std::ifstream fisierIN("eratostene1.in");
    fisierIN >> n;
    for (UL i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        if (nr == 2 || ((nr & 1) && sieve[(nr - 1) / 2] == 0))
        {
            ++nr_primes;
        }
    }
    std::ofstream fisierOUT("eratostene1.out");
    fisierOUT << nr_primes;
}


// ID: #3312.