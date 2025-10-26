#include <fstream>
#include <algorithm>
#include <cmath>
#include <climits>
using US = unsigned short;
using ULL = unsigned long long;
const ULL primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59};
/* 1 <= N <= 5.000;
 * 10 <= M <= pow(10, 18);
 * 1 <= nr <= M (I think).
 */
US N;
ULL M, nr;


// Important note: the whole program is actually faster if we do
// exponentiation in O(exponent) time, and my guess for the reason
// is because our exponents are pretty small (primes below 60),
// and so the added overhead of fast exponentiation, and such
// small numbers, makes it not worth it to use it for the purpose
// of checking if a^b is bigger than 'nr' (and otherwise (calculate)
// and return a^b).
ULL my_pow(const ULL &a, const ULL &b)
{
    ULL res = 1;
    for (ULL i = 1; i <= b; ++i)
    {
        // this would be just '<' if the operation 'nr / a' would be
        // entirely accurate, i.e. if it would involve decimals etc.,
        // but since involving decimals can lead to inaccuracies,
        // we, instead, just do '<=', and, in the case that 'res'
        // will be equal to 'nr', we'll take care of that in the
        // get_pow1() function, since we always check there that
        // the resulting (perfect) power be '<' than nr.
        // Example for which it fails if it isn't '<=':
        // 944096184370337 -> gives 944096109465609 instead of 944096170917904.
        if (res <= nr / a)
        {
            res *= a;
        }
        else
        {
            return nr;
        }
    }
    return res;
}


ULL fast_exp(ULL a, ULL b)
{
    ULL answer = 1;
    while (b != 0)
    {
        if (b & 1)
        {
            answer *= a;
        }
        a *= a;
        b >>= 1;
    }
    return answer;
}


/**
 * @brief: returns the highest number 'base' such that base ^ @param prime < @param nr.
 */
ULL get_pow1(const ULL &nr, const ULL &prime)
{
    ULL res_base = 1;
    ULL left = 1, right = nr - 1, mid;
    while (left <= right)
    {
        // Equal to (left + right) / 2; doing it like this since
        // (left + right) / 2, and specifically 'left + right', might overflow
        // (even if the program gets accepted if we don't do it like this).
        mid = left + (right - left) / 2;
        const ULL aux = my_pow(mid, prime);

        if (aux < nr)
        {
            res_base = std::max(res_base, mid);
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return res_base;
}


/**
 * @brief: returns the closest perfect power of a number @param nr;
 * if two perfect powers of equal "distance" to @param nr are found,
 * the smaller one gets returned.
 */
ULL get_pow2(const ULL &nr)
{
    ULL lower_pow = ULLONG_MAX, higher_pow = ULLONG_MAX;
    for (const ULL &prime : primes)
    {
        ULL res_base = get_pow1(nr, prime);

        // Not hard to see the only possible candidates
        // are res_base ^ prime or (res_base + 1) ^ prime
        // (lower and higher powers, respectively)
        // (this is pretty important actually!).
        ULL aux1 = fast_exp(res_base, prime),
            aux2 = fast_exp(res_base + 1, prime);

    UPDATE_POWS:
        if (nr - aux1 < nr - lower_pow)
        {
            lower_pow = aux1;
        }
        // it *is* possible that (res_base + 1) ^ prime be > M,
        // so we need to take care of that, since the problem
        // specificies that we find the closest power *IN* the
        // interval [1, M].
        if (aux2 <= M && aux2 - nr < higher_pow - nr)
        {
            higher_pow = aux2;
        }
    }

    if (nr - lower_pow <= higher_pow - nr)
    {
        return lower_pow;
    }
    return higher_pow;
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("abx.in");
    std::ofstream fisierOUT("abx.out");
    fisierIN.tie(NULL);
    fisierOUT.tie(NULL);

    fisierIN >> N >> M;
    for (US i = 0; i < N; ++i)
    {
        fisierIN >> nr;
        fisierOUT << get_pow2(nr) << "\n";
    }

    fisierIN.close();
    fisierOUT.close();
    return 0;
}


// ID: #2960.


/* how to do the checking with fast exponentiation:

ULL fast_exp(ULL a, ULL b, bool check_higher = 0)
{
    ULL answer = 1;
    while (b != 0)
    {
        if (b & 1)
        {
            if (check_higher)
            {
                // this would be just '<' if the operation 'nr / a' would be
                // entirely accurate, i.e. if it would involve decimals etc.,
                // but since involving decimals can lead to inaccuracies,
                // we, instead, just do '<=', and, in the case that 'answer'
                // will be equal to 'nr', we'll take care of that in the
                // get_pow1() function, since we always check there that
                // the resulting (perfect) power be '<' than nr.
                // Example for which it fails if it isn't '<=':
                // 944096184370337 -> gives 944096109465609 instead of 944096170917904.
                if (answer <= nr / a)
                {
                    answer *= a;
                }
                else
                {
                    return nr;
                }
            }
            else
            {
                answer *= a;
            }
        }
        if (check_higher)
        {
            // same thing with '<=' instead of '<' as above;
            // also, it is not hard to see that if b = 1, then it doesn't matter
            // whether 'a' gets bigger than nr, or overflows, or whatever, since
            // we won't multiply it again with answer, or do any other operation
            // with it, since we'll just exit the loop.
            // also, doing 'nr / (answer * a)' doesn't really work because
            // 'answer * a' can overflow and stuff and give erroneous results,
            // so we just do 'a <= nr / a'.
            if (a <= nr / a || b == 1)
            {
                a *= a;
            }
            else
            {
                return nr;
            }
        }
        else
        {
            a *= a;
        }
        b >>= 1;
    }
    return answer;
}

*/