#include <iostream>
using LL = long long;
using ULL = unsigned long long;
// 'minus_one_mod' is the modular inverse of -1, mod (10^9 + 7).
const ULL M = 1e9 + 7, minus_one_mod = M - 1, MAX_k = 1e5;
ULL n, k;
ULL fact[MAX_k + 3], rev_fact[MAX_k + 3];


ULL mod_inverse(LL p, LL m = M)
{
    p %= m;
    if (p < 0)
    {
        p += m;
    }

    auto ext_euclid = [](LL a, LL b = M)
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

        return old_s;
    };
    LL modular_inverse = ext_euclid(p);
    if (modular_inverse < 0)
    {
        modular_inverse += m;
    }
    return modular_inverse;
}


ULL mod_exp(ULL base, ULL exponent, ULL modulus = M)
{
    ULL result = 1;
    base %= modulus;  
    while (exponent > 0)
    {
        if (exponent % 2 != 0)
        {
            result = (result * base) % modulus;
        }
        base = (base * base) % modulus;
        exponent >>= 1;  
    }
    return result;
}


LL my_mod(const LL &dividend, const LL &modulus = M)
{
    LL modulo = dividend % modulus;
    return modulo >= 0 ? modulo : modulo + modulus;
}


inline void precalc()
{
    fact[0] = 1;
    // fact[q] = factorial(q) % M (q! % M).
    for (ULL i = 1; i <= MAX_k + 2; ++i)    
    {
        fact[i] = (fact[i - 1] * i) % M;
    }

    rev_fact[0] = n;
    // rev_fact[q] = factorial(n) / factorial(n - q - 1) (mod M in this case);
    // so it's like a factorial from top to bottom. For example:
    // rev_fact[0] = n, rev_fact[1] = n * (n - 1), rev_fact[2] = n * (n - 1) * (n - 2) etc.,
    // thus you also have:
    // rev_fact[q] = n * (n - 1) * (n - 2) * ... * (n - q) (the whole thing mod M in this case).
    for (ULL i = 1; i <= MAX_k + 2; ++i)
    {
        rev_fact[i] = (rev_fact[i - 1] * (n - i)) % M;
    }
}


int main()
{
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    
    std::cin >> n >> k;
    // Very important for it to be '<=' and not '<',
    // otherwise we get erroneous stuff (i.e. stuff equal to 0
    // in the denominator or numerator) down below.
    ULL res = 0;
    if (n <= k + 2)
    {
        for (ULL i = 1; i <= n; ++i)
        {
            res = (res + mod_exp(i, k)) % M;
        }
        std::cout << res;
    }
    else
    {
        precalc();
        
        ULL y_i = 0, prod_frac = 1, aux = my_mod(rev_fact[k + 2] * mod_inverse(rev_fact[0]));
        for (ULL i = 1; i <= k + 2; ++i, prod_frac = 1)
        {
            y_i = my_mod(y_i + mod_exp(i, k));

            // Note: no, division doesn't work instead of modular inverse,
            // because it's all mod M, so the property that one is divisible
            // by another doesn't really remain after we've modulo'd it.
            prod_frac = my_mod(prod_frac * aux);  // Current numerator (WITH (n - i) INCLUDED). 
            prod_frac = my_mod(prod_frac * mod_inverse(n - i));  // DIVIDE BY (n - i)

            // Note: operator '*' has higher precedence than operator '%', so if we want
            // to do 'a * (b * c) % M', we should write 'a * ((b * c) % M)' ;d
            // But I guess it's more elegant (and legible...) to use a custom 'my_mod' function.
            prod_frac = my_mod(prod_frac * my_mod(mod_inverse(fact[i - 1]) * mod_inverse(fact[k + 2 - i])));

            // We only multiply by -1 IFF the parity of i and k is NOT the same
            // (see bottom for full details + example), which means iff i % 2 == k % 2,
            // then the current denominator is positive.
            // Or I guess you could multiply it by -1 every other time or something,,,,
            if (i % 2 != k % 2)
            {
                prod_frac = (prod_frac * minus_one_mod) % M;
            }

            res = my_mod(res + my_mod(y_i * prod_frac));
        }
        
		std::cout << res;
    }
    return 0;
}


/*
Proof of the uniqueness of the interpolating polynomial (and also of the
fact that it'll be equal to our initial polynomial), also some explanations
about other stuff etc.:
https://en.wikipedia.org/wiki/Polynomial_interpolation#Uniqueness_of_the_interpolating_polynomial

About Lagrange polynomial(s):
https://en.wikipedia.org/wiki/Lagrange_polynomial

Also (problem F):
https://codeforces.com/blog/entry/23442
*/

/*
About the 'i % 2 != k % 2' thing:
Well, the way I did it, is that I've just taken some values for i and k, and
observed the sign of the denominator, along with the parity of k and i, and
in the end, I deduced it; although, it wouldn't anger me at all to find a
proof of this fact, too (i.e., given some 'k', an 'i', and a 'j' that runs from 1 to k + 2,
with j != i, prove that
(i - j) * (i - j - 1) * ... * (i - (i - 1)) * (i - (i + 1)) * ... * (i - (k + 2)) > 0 iff i % 2 = k % 2.)
*/


// ID: #3123.


// :: #3237# next :)


/*
(the) fun(ny) stuff:
(i-1)...1  = 1*2*3*...*(i-1) [3]
-1...-k - 2 = -1 * (1*2*3*...*(k + 2 - i)) [4]

(n-1)...(n-i+1)     [1]
(n-i-1)...(n-k-2)   [2]

revfact[k + 2] = n*(n-1)*...*(n-(k+2))
revfact[i] = n*(n-1)*(n-2)*(n-3)*...*(n-i)

revfact[k + 2] / revfact[i] = [2]

revfact[i - 1] = n*(n-1)*(n-2)*...*(n-i+1[n-(i-1)])
revfact[0] = n
	


revfact[i - 1]/revfact[0] = [1]


i = 1: (n-2)*(n-3), (i-2)*(i-3)
i=2: (n-1)*(n-3), (i-1)*(i-3)
i=3: (n-1)*(n-2), (i-1)*(i-2)
;;;
i-(i+1)...i-(k+2)
i-i-1,i-i-2,i-i-3...i-(k+2)
-1,-2,-3,...,i-(k+2)
-1 * 1,2,3,...,(k+2)-i
;;;;;;;;;;;
i=1: (n-2)*(n-3)*(n-4)*(n-5), (i-2)*(i-3)*(i-4)*(i-5)
i=2: (n-1)*(n-3)*(n-4)*(n-5), (i-1)*(i-3)*(i-4)*(i-5)
i=3: (n-2)*(n-1)*(n-4)*(n-5), (i-2)*(i-1)*(i-4)*(i-5)
i=4: (n-2)*(n-3)*(n-1)*(n-5), (i-2)*(i-3)*(i-1)*(i-5)
i=5: (n-2)*(n-3)*(n-4)*(n-1), (i-2)*(i-3)*(i-4)*(i-1)
*/