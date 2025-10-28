// Code for calculating the number of combinations n choose k,
// modulo some number M.
#include <iostream>
typedef long long LL;
typedef unsigned long long ULL;
const ULL M = 1;


// Function which calculates the number of combinations N choose K, modulo
// some number M, per se.
// All other needed functions are encapsulated in this one (via lambdas),
// so that it may be all in one place nicely.
// Time complexity: O(m).
ULL Combinations(ULL N, ULL K, ULL m = M)
{
    // Returns the factorial of a number, modulo some number M.
    // O(m).
    auto factorial = [](ULL a, ULL m = M)
    {
        ULL res = 1;
        for (ULL i = 2; i <= a; ++i) 
        {
            res = (res * i) % M;
        }
        return res;
    };

    // Function which calculates the modular inverse of a number p,
    // with the modulo 'm'.
    // O(log2(m)).
    auto mod_inverse = [](LL p, LL m = M)
    {
        // Extended Euclidean algorithm.
        auto ext_euclid = [](LL a, LL m = M)
        {
            LL old_r = a, r = m;
            LL old_s = 1, s = 0;
            LL old_t = 0, t = 1;
            LL q, new_r, new_s, new_t;
            while (r != 0)
            {
                q = old_r / r;
                new_r = old_r % r;
                new_s = old_s - q * s;
                new_t = old_t - q * t;
                old_r = r, r = new_r;
                old_s = s, s = new_s;
                old_t = t, t = new_t;
            }
            return old_s;
        };
        LL modular_inverse = ext_euclid(p);
        while (modular_inverse < 0)
        {
            modular_inverse += m;
        }
        return modular_inverse;
    };
    
    return (((factorial(N) * mod_inverse(factorial(K))) % m) * mod_inverse(factorial(N - K))) % m;
}