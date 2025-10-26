#include <fstream>
#include <utility>
#include <vector>
using namespace std;
using US = unsigned short;
using ULL = unsigned long long;
ULL b;
US nr_diff_primes;
ULL bound, denom, nr_sols = 1;
vector<pair<ULL, ULL>> sols;


struct PrimeFactorisation
{
    ULL prime, occ_prime;
};
vector<PrimeFactorisation> prime_facs_map;


void get_divs(US cur_index, ULL cur_divisor)
{
    if (cur_index == nr_diff_primes)
    {
        ULL u = cur_divisor;
        ULL v = (bound * bound) / cur_divisor;
        sols.push_back({(bound + u) / denom, (bound + v) / denom});
        return;
    }

    for (US i = 0; i <= prime_facs_map[cur_index].occ_prime; ++i)
    {
        get_divs(cur_index + 1, cur_divisor);
        cur_divisor *= prime_facs_map[cur_index].prime;
    }
}


// Get prime factors of bound^2 in O(sqrt(bound)).
void get_prime_facs(ULL aux_bound)
{
    ULL cnt = 0;
    if (aux_bound % 2 == 0)
    {
        while (aux_bound % 2 == 0)
        {
            ++cnt;
            aux_bound /= 2;
        }
        // The number of times the current prime factor appears in the prime factorisation
        // of bound^2 is the number of times the current prime factor appears in the prime
        // factorisation of 'bound', times 2 (not hard to see).
        cnt *= 2;
        nr_sols *= cnt + 1;
        prime_facs_map.push_back({2, cnt});
    }
    
    for (ULL cur_prime_fac = 3; cur_prime_fac * cur_prime_fac <= aux_bound; cur_prime_fac += 2)
    {
        if (aux_bound % cur_prime_fac == 0)
        {
            cnt = 0;
            while (aux_bound % cur_prime_fac == 0)
            {
                ++cnt;
                aux_bound /= cur_prime_fac;
            }
            cnt *= 2;
            nr_sols *= cnt + 1;
            prime_facs_map.push_back({cur_prime_fac, cnt});
        }
    }
    if (aux_bound > 1)
    {
        nr_sols *= 3;  // = 2 + 1
        prime_facs_map.push_back({aux_bound, 2});
    }
    nr_diff_primes = prime_facs_map.size();
}


int main()
{
    // Maximum value of b is 10^9, sqrt(10^9) ~ 31.622, biggest number lower than 31.622 with
    // maximum number of different prime factors is 30.030 = 2 * 3 * 5 * 7 * 11 * 13, i.e. 6 prime factors.
    prime_facs_map.reserve(6);
    ifstream fin("armonica.in");

    fin >> b;
    if (b % 2)
    {
        bound = b;
        denom = 2;
    }
    else
    {
        bound = b / 2;
        denom = 1;
    }
    
    get_prime_facs(bound);
    ofstream fout("armonica.out");
    fout << nr_sols << "\n";

    get_divs(0, 1);
    for (const auto &sol : sols)
    {
        fout << sol.first << " " << sol.second << "\n";
    }
}


// Note:
// The reason why the formulas for 'b' odd (a = (b + u) / 2, c = (b + v) / 2) don't also work for 'b'
// even (kind of) is that if we have a = (b + u) / 2 and c = (b + v) / 2, where u * v = b^2, for u, v,
// divisors of b^2 then it is not hard to see that 'a' is not a natural number if b + u isn't divisible
// by 2. Let's take a closer look at the case when 'b' is odd:
// If 'b' is odd, then it won't contain 2 in its prime factorisation, and since we know how
// the prime factors form the divisors and all, it also won't have any even divisors.
// It is the same for b^2 (or b raised to any power, really), since what we're doing is just
// multiplying those prime factors by themselves, and since there are no 2's in the prime
// factorisation, it is not hard to see that the result (b^2) also won't contain any 2's in its
// prime factorisation, and *thus* it won't have any even divisors.
// Since 'b^2' is odd, and it always has odd divisors, and an odd number + an odd number makes
// up an even number, it results that (b + u) and (b + v) are always divisible by 2, thus always
// producing natural numbers.
// However, if b is even, then b^2 (or b^n, for integer n > 0) will also be even, meaning it has
// 2's in its prime factorisation. It must have even divisors, but it is not necessary for it
// to have odd divisors; it is however very likely for that to be the case. If it has odd divisors
// then we will have a case of adding an even number and an odd number whose result is (an) *odd* (number);
// that means that one of (b + u) or (b + v) will be odd, therefore not getting only natural numbers;
// you can easily fix this, though, by checking every time if the two sums are divisible by 2 / even.
// *BUT*, why do that, when for the case when b is even you have some other formulas for 'a' and 'c'
// which don't need any checking and always yield natural numbers (probably because it'll be a little
// more complicated that way...) ?
// BTW, if, from the equality (2a - b)(2c - b) = b^2, you replace b with 2k + 1, then work out stuff,
// you do indeed end up with the formulas a = (b + u) / 2, c = (b + v) / 2, where u, v are divisors of b^2.

// Note2: You can't use an unordered_set with elements being an std::pair (i.e. with its key being an std::pair);
// see this: https://www.techiedelight.com/use-pair-key-std-unordered_set-cpp/.

// Note3: Not unexpectedly, you can do this just as well if you don't take the 2 separate cases when 'b'
// is odd and when it's even; instead, when arriving at a pair of divisors, you just have to see if the
// solution pair it gives (i.e. the pair (a, c)) will have *both* numbers be natural or not (if they're
// not, we just don't put this pair into the vector of solutions, and continue to the other pairs of divisors);
// it's obvious we will find *all* the solution pairs this way (LE: apparently I briefly talked about this above,
// heh, didn't even remember that).
// Source using this idea: https://www.pbinfo.ro/detalii-evaluare/26854122.


// ID: #2106.
