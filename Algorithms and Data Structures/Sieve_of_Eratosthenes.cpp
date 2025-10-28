/*#include <math.h>
#include <iostream>


const unsigned limit = 100;  // up to what number
const unsigned sieve_bound = (limit - 1) / 2; // last index of sieve
unsigned cross_limit = (floor(sqrt(limit)) - 1) / 2;
bool sieve[sieve_bound + 1];


void eratosthenes()
{
    for (unsigned i = 1; i <= cross_limit; ++i)
    {
        if (sieve[i] == 0)
        {
            for (unsigned j = 2 * i * (i + 1); j <= sieve_bound; j += 2 * i + 1)
            {
                sieve[j] = true;
            }
        }
    }
}*/


// Taken from Project Euler's Problem 10's Overview.
// More general:

const unsigned long n = 1000000UL;  // limit
// V[x] = 0, if x is prime, otherwise V[x] = 1.
bool sieve[n + 1];

void eratosthenes()
{
    // Note: Neither 0 nor 1 are prime, however we can just
    // ignore them, and in the case those values would be needed too,
    // we could just make a trivial modification of our current algorithm.
    sieve[0] = sieve[1] = 1;
    
    for (unsigned long i = 2; i * i <= n; ++i)
    {
        // if 'i' is prime.
        if (sieve[i] == 0)
        {
            for (unsigned long j = i * i; j <= n; j += i)
            {
                sieve[j] = 1;
            }
        }
    }
}
