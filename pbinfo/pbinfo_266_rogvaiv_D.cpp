#include <fstream>
#include <cstring>
#include <iostream>
typedef unsigned long UL;
typedef unsigned long long ULL;
constexpr ULL MODULO_NR = 1000000007ULL;
typedef unsigned short big_nr[1000001];
ULL remainder;
char stringed_nr[1000001];
big_nr n;  // 1 <= n < 10^10^6


void convert()
{
    n[0] = strlen(stringed_nr);
    for (UL i = 1; i <= n[0]; ++i)
    {
        n[i] = stringed_nr[n[0] - i] - '0';
    }
}


ULL divide(big_nr x, ULL n)
{
    ULL r = 0;
    for (UL i = x[0]; i >= 1; --i)
    {
        r = 10 * r + x[i];
        x[i] = r / n;
        r %= n;
    }
    // In order to not have any insignificant zeroes.
    for (; x[x[0]] == 0 && x[0] > 1; --x[0]);
    return r;
}


ULL mod_exp(ULL exponent, ULL base = 7ULL, ULL modulus = MODULO_NR)
{
    ULL result = 1;
    base %= modulus;
    while (exponent > 0)
    {
        if (exponent % 2 != 0)
        {
            result = (result * base) % modulus;
        }
        exponent >>= 1;
        base = (base * base) % modulus;
    }
    return result;
}


int main()
{
    std::ifstream fisierIN("rogvaiv.in");
    fisierIN >> stringed_nr;
    convert();
    ULL remainder = divide(n, MODULO_NR - 1);
    std::cout << remainder;
    std::ofstream fisierOUT("rogvaiv.out");
    fisierOUT << mod_exp(remainder);
}


// Note: Fermat's Little Theorem says that if p is a prime number,
// and a is not divisible by p, then:
// a ^ (p - 1) = 1 (mod p)
// Since we need to calculate 7^n % MOD_NR, and since,
// by FLT, we have 7^(MOD_NR - 1) = 1 (mod MOD_NR), we can instead
// find n % (MOD_NR - 1) and just do 7^(n % (MOD_NR - 1)) % MOD_NR;
// the explanation lies in the fact that, since
// a^(p - 1 + n) % p = a^n % p, then 
// a^(n % (p - 1)) % p = a^(p - 1 + n) % p, for p prime, since no
// matter how big 'n' is, it always "wraps around" p - 1 (ergo the 'n % (p - 1)'),
// when the whole expression is taken mod p...
// Also a proof of the fact...:
// https://www.reddit.com/r/HomeworkHelp/comments/eboumh/university_cryptography_how_can_i_prove_am_mod_p/
// ALSO SEE HACKERRANK PROBLEM TOWER 3-COLORING.
// Well, basically, a simpler proof for the following: for any integer 'a' and prime
// number 'p', and positive integer 'n', a^n = a^(n % (p - 1)) (mod p), would be:
// since any integer q can be written as q = floor(q / z) * z + q % z, for some integer 'z',
// we may choose 'z' to be exactly 'p - 1' and thus write 'n' as
// n = floor(n / (p - 1)) * (p - 1) + n % (p - 1). We obtain
// a^n = a^(floor(n / (p - 1)) * (p - 1) + n % (p - 1)) = a^(floor(n / (p - 1)) * (p - 1)) * a^(n % (p - 1)).
// By Fermat's Little Theorem, b^(p - 1) = 1 (mod p), for integer 'b', prime 'p' and b is *NOT* a multiple of 'p'.
// Notice that we can write a^(floor(n / (p - 1)) * (p - 1)) as (a^(floor(n / (p - 1))))^(p - 1), and thus obtain
// a number of the form b^(p - 1), in this case b = a^(floor(n / (p - 1))), which results in the fact that
// a^(floor(n / (p - 1)) * (p - 1)) = 1 (mod p) => a^n = 1 * a^(n % (p - 1)) (mod p) =>
// a^n = a^(n % (p - 1)) (mod p), Q.E.D.
// As a side note, if we were to instead take (a^(p - 1))^(floor(n / (p - 1)) * (p - 1)), then this also
// equals 1, modulo p, since what we're doing is that we are multiplying a^(p - 1) by itself
// 'floor(n / (p - 1)) * (p - 1)' times, i.e. we have an expression of the form (q * q * ... * q) % p =
// = ((q % p) * (q % p) * ... * (q % p)) [quite fundamental fact], and since a^(p - 1) = 1 (mod p), by FLT,
// the whole expression will transform in (1 * 1 * ... * 1) % p = 1 % p, so we're fine in this case as well.
// I also put this side note just in case one wasn't sure how the number would result in 1, modulo p,
// if we were to swap the exponents (which we're allowed to, in this case, by rules of exponentiation).


// ID: #2018.
