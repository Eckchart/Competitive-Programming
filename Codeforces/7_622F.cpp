#include <iostream>
using LL = long long;
using ULL = unsigned long long;
const ULL M = 1e9 + 7, minus_one_mod = M - 1, MAX_k = 1e6;
ULL n, k, sum;
ULL fact[MAX_k + 3], rev_fact[MAX_k + 3];


ULL mod_inverse(LL p, const LL &m = M)
{
    p %= m;
    if (p < 0)
    {
        p += m;
    }

    auto ext_euclid = [&](const LL &a, const LL &b = M)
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


ULL mod_exp(ULL base, ULL exponent, const ULL &modulus = M)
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


LL my_mod(LL dividend, const LL &modulus = M)
{
    LL modulo = dividend % modulus;
    return modulo >= 0 ? modulo : modulo + modulus;
}


inline void precalc()
{
    fact[0] = 1;
    for (ULL i = 1; i <= MAX_k + 2; ++i)    
    {
        fact[i] = (fact[i - 1] * i) % M;
    }

    rev_fact[0] = n;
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
    if (n <= k + 2)
    {
        for (ULL i = 1; i <= n; ++i)
        {
            sum = (sum + mod_exp(i, k)) % M;
        }
        std::cout << sum;
    }
    else
    {
        precalc();
        
        ULL res = 0, y_i = 0;
        ULL aux = my_mod(rev_fact[k + 2] * mod_inverse(rev_fact[0])), prod_frac = aux;

        for (ULL i = 1; i <= k + 2; ++i, prod_frac = aux)
        {
            y_i = my_mod(y_i + mod_exp(i, k));

            prod_frac = my_mod(prod_frac * mod_inverse(n - i));
            prod_frac = my_mod(prod_frac * my_mod(mod_inverse(fact[i - 1]) * mod_inverse(fact[k + 2 - i])));

            if (i % 2 != k % 2)
            {
                prod_frac = (prod_frac * minus_one_mod) % M;
            }

            res = my_mod(res + my_mod(y_i * prod_frac));
        }
        
		std::cout << res;
    }
}
