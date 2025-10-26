#include <iostream>
typedef long long LL;
typedef unsigned long long ULL;
const ULL MODULO = 666013;
ULL n;  // 1 <= n <= 1.000


// Returns the factorial of a number, modulo some number 'MODULO'.
// O(m).
ULL factorial(ULL a, ULL m = MODULO)
{
    ULL res = 1;
    for (ULL i = 2; i <= a; ++i)
    {
        res = (res * i) % m;
    }
    return res;
}


// Function which calculates the modular inverse of a number p,
// with the modulo 'm'.
// O(log2(m)).
ULL mod_inverse(LL p, LL m = MODULO)
{
    // Extended Euclidean algorithm.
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
        return old_s;
    };
    LL modular_inverse = ext_euclid(p, m);
    if (modular_inverse < 0)
    {
        do
        {
            modular_inverse += m;
        } while (modular_inverse < 0);
    }
    return modular_inverse;
}


// Function which calculates the number of combinations N choose K, modulo
// some number MODULO, per se.
// O(m).
ULL Combinations(ULL N, ULL K, ULL m = MODULO)
{
    return (((factorial(N) * mod_inverse(factorial(K))) % m) * (mod_inverse(factorial(K)))) % m;
}


int main()
{
    std::cin >> n;
    // We don't have to divide by anything, since we can instead just compute
    // the multiplicative inverse (i.e. modular inverse) of n + 1, modulo 'MODULO'
    // (i.e. 666013), and multiply that with the result of our 'Combinations' function,
    // all modulo 'MODULO', since the product can surpass 'MODULO'.
    std::cout << ((Combinations(2 * n, n)) * mod_inverse(n + 1)) % MODULO;
}