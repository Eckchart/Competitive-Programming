#include <fstream>
#include <cmath>
#include <bitset>
#include <vector>
using namespace std;
using LL = long long;
const int SQRT_MAX_NR = 1e7;  // Maximum number for task 1 and 3, that is.
bitset<SQRT_MAX_NR + 1> is_prime;
vector<int> primes = {2};


inline bool is_perf_sq(const LL &nr)
{
    return sqrt(nr) == floor(sqrt(nr));
}


inline bool is_fib(const LL &nr)
{
    return is_perf_sq(5 * nr * nr + 4) || is_perf_sq(5 * nr * nr - 4);
}


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;

    for (int j = 4; j <= SQRT_MAX_NR; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= SQRT_MAX_NR; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= SQRT_MAX_NR; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }

    for (int cand_prime = 3; cand_prime <= SQRT_MAX_NR; cand_prime += 2)
    {
        if (is_prime[cand_prime] == 0)
        {
            // Note: it may have been very useful to also *precalculate* the length
            // (number of digits) of every prime here, especially given more stringent
            // constraints.
            primes.emplace_back(cand_prime);
        }
    }
}


inline short get_nr_digits(const LL &nr)
{
    return floor(log10(nr)) + 1;
}


bool is_economic(LL &nr)
{
    short nr_digits_nr = get_nr_digits(nr);
    short prime_fac_digits = 0;

    // We've only made an array for primes up to 10^7, but since
    // we only check until the square root of the number, and the
    // maximum value of the number is 10^14, whose square root is
    // exactly 10^7, we do not need greater primes.
    for (const int &prime : primes)
    {
        if (nr % prime == 0)
        {
            // 'floor(log10(prime)) + 1' is, visibly, the number of digits of the prime
            // itself, no reason not to initialise the variable with that (rather than
            // initialising the variable with 0 and adding that at the end etc.).
            short cur_pow_digits = get_nr_digits(prime), exp = 0;

            while (nr % prime == 0)
            {
                nr /= prime;
                ++exp;
            }
            
            cur_pow_digits += get_nr_digits(exp) - (exp == 1);
            prime_fac_digits += cur_pow_digits;

            if (prime_fac_digits >= nr_digits_nr)
            {
                return false;
            }
        }
    }

    if (nr > 1)
    {
        prime_fac_digits += get_nr_digits(nr);
    }

    return nr_digits_nr > prime_fac_digits;
}


int main()
{
    eratosthenes();

    ifstream fin("prime1.in");

    short c, n;
    fin >> c >> n;

    switch (c)
    {
    case 1:
    {
        short nr_fib_primes = 0;

        while (n--)
        {
            int nr;
            fin >> nr;

            if (is_prime[nr] == 0 && is_fib(nr))
            {
                ++nr_fib_primes;
            }
        }
        
        ofstream fout("prime1.out");

        fout << nr_fib_primes;
        
        break;
    }
    case 2:
    {
        short nr_economic_nrs = 0;

        while (n--)
        {
            LL nr;
            fin >> nr;

            nr_economic_nrs += is_economic(nr);
        }

        ofstream fout("prime1.out");

        fout << nr_economic_nrs;
        
        break;
    }

    default:
    {
        short res_nr = n;

        while (n--)
        {
            int nr;
            fin >> nr;

            // Alternatively, since Goldbach's Strong Conjecture has been checked for
            // values up to 4 * 10^18 (and it's like, probably definitely true for values
            // < 2^64, and also, probably definitely true in general), you could have just
            // counted how many of the given numbers are odd, and for every odd number, if
            // the odd number - 2 were prime, decrement the counter (or, equivalently, counted
            // how many numbers are even (besides 2 (!!!)) and subtracted that amount from n);
            // Also see indications page for this (alternative solution).
            for (const int prime : primes)
            {
                if (prime > nr / 2)
                {
                    break;
                }

                if (is_prime[nr - prime] == 0)
                {
                    --res_nr;
                    break;
                }
            }
        }

        ofstream fout("prime1.out");

        fout << res_nr;
    }
    }
}


// ID: #2129.