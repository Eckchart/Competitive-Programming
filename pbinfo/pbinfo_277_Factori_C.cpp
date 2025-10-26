#include <fstream>
typedef unsigned U;
typedef unsigned long UL;
const U MAX_NR = 60000;
// 2 <= nr <= 60.000 (except the last one (i.e. the last number
// which is always 0 to mark the end))
U nr;
bool sieve[MAX_NR + 1];

// It is very important that this be declared globally
// (otherwise we'd just get shown the output of the last number,
// i.e. it kind of delets the current contents of the output file
// everytime we open it for a new number).
std::ofstream fisierOUT("factori.out");


// Why not use fast exponentiation, instead of
// normal one (making the custom my_pow() function etc.),
// since we'd either way make a custom function.
UL fast_exp(UL a, UL b)
{
    UL res = 1;
    for (; b != 0; a *= a, b >>= 1)
    {
        // i.e. if b is odd
        if ((b & 1) != 0)
        {
            res *= a;
        }
    }
    return res;
}


void eratosthenes()
{
    for (U i = 2; i * i <= MAX_NR; ++i)
    {
        if (sieve[i] == 0)
        {
            for (U j = i; j <= MAX_NR / i; ++j)
            {
                sieve[i * j] = 1;
            }
        }
    }
}


void prime_factors(U& n)
{
    // Since we can encounter numbers like 60000!, I reckon
    // this should better be unsigned long (rather than unsigned etc.) 
    // In fact, the lowest integer x for which 2^x > 60000! is 865.809.
    UL nr_of_cur_prime_facs = 0;
    
    for (U cur_nr = 2; cur_nr <= n; ++cur_nr)
    {
        // Note: we just have to find all the primes lower than or
        // equal to the current n; it doesn't matter if a prime
        // divides n (not n!) itself or not (and if we put a condition
        // like that, we get erroneous output), since all primes lower
        // than or equal to n divide n! anyway (not hard to see),
        // but not necessarily n itself :)
        if (sieve[cur_nr] == 0)
        {
            // Calculating the exponent of the prime factor using
            // Legendre's Formula here. Link explaining it:
            // https://en.wikipedia.org/wiki/Legendre%27s_formula
            for (UL i = 1; fast_exp(cur_nr, i) <= n; ++i)
            {
                nr_of_cur_prime_facs += n / fast_exp(cur_nr, i);
            }
            fisierOUT << nr_of_cur_prime_facs << " ";
            nr_of_cur_prime_facs = 0;  // Resetting.
        }
    }
    fisierOUT << "\n";
}


int main()
{
    eratosthenes();

    std::ifstream fisierIN("factori.in");
    while (fisierIN >> nr && nr)
    {
        prime_factors(nr);
    }
}


// ID: #2175.