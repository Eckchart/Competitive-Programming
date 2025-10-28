// Function that calculates the modular inverse of a number 'p', with the
// modulus 'm'. It's probably best for everything to be of a signed type
// (besides maybe the function's itself type), since inside the function,
// we'll also have variables with negative values...
// This method is explained here:
// 'https://infoarena.ro/problema/inversmodular'.
// (Time) complexity: ~O(log2(n)) (where 'n' is the modulus).
#include <iostream>
#include <cstring>
#include <math.h>
using namespace std;
typedef long long LL;
typedef unsigned long long ULL;


ULL mod_inverse(LL p, LL m)
{
    // p % m will never be zero, since p and m have to be coprime :)
    p %= m;
    while (p < 0)
    {
        p += m;
    }
    
    auto ext_euclid = [](LL a, LL b)
    {
        LL old_r = a, r = b;
        LL old_s = 1, s = 0;
        LL old_t = 0, t = 1;
        LL q, new_r, new_s, new_t;
        while (r != 0)
        {
            q = old_r / r;
            new_s = old_s - s * q;
            new_t = old_t - t * q;
            new_r = old_r % r;
            old_r = r, r = new_r;
            old_s = s, s = new_s;
            old_t = t, t = new_t;
        }
        // We only return the coefficient of 'x', as explained in the link.
        return old_s;
    };
    LL modular_inverse = ext_euclid(p, m);
    if (modular_inverse < 0)
    {
        modular_inverse += m;
    }
    return modular_inverse;
}


// Note: if 'm' (the modulus) is prime, then the modular inverse may be more easily
// calculated in O(log2(m)) time complexity as well by obtaining the result of
// (A^(m - 2)) % m (where 'A' is the number whose modular inverse we want), which we *can*
// do by binary exponentiation.