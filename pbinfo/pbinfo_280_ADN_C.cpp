#include <fstream>
#include <algorithm>  // std::fill()
typedef unsigned long UL;
const UL MAX_NR = 5000000;
UL N;  // 1 <= N <= 5.000.000
UL nr_pairs = 0;
// product_primes[x] represents the product
// of the primes in the prime factorisation of x.
UL product_primes[MAX_NR + 1];


// More details on the problem's 'indications' page.
void eratosthenes()
{
    // Initialise all elements with 1.
    std::fill(product_primes, product_primes + N + 1, 1);

    for (UL i = 2; i <= N; ++i)
    {
        if (product_primes[i] == 1)  // if 'i' is prime
        {
            for (UL j = 1; j <= N / i; ++j)
            {
                product_primes[i * j] *= i;
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("adn.in");
    fisierIN >> N;
    eratosthenes();
    for (UL i = 1; i <= N; ++i)
    {
        nr_pairs += N / product_primes[i];
    }
    std::ofstream fisierOUT("adn.out");
    fisierOUT << nr_pairs;
}


// Given two integers A and B, with B >= A, the number of multiples of
// A, less than B, is floor(B / A) (i.e. the whole part of the division).
// Returning to our problem, from the 'indications' page, a number P
// inherits a number R if P is a multiple of product_primes[R] (not hard
// to observe and understand). Therefore, we need to find all the multiples
// of product_primes[R] (including product_primes[R] itself) *less than or
// equal to* N, which, as we said above, means finding floor(N / product_primes[R]).
// The problem literally says that we need to find these, for every 1 <= P, R <= N,
// so we just go from 1 to N (inclusive for both) and always calculate the multiples
// for product_primes[__current_index__], adding those to a sum variable, outputting
// the sum variable in the end.


// ID: #2148.