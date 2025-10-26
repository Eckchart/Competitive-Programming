#include <iostream>
#include <vector>
#include <bitset>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
const int MAX_SQRT_N = 1e6;
LL res = 1;
vector<int> primes = {2};
bitset<MAX_SQRT_N + 1> is_prime;


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;
    
    for (int j = 4; j <= MAX_SQRT_N; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= MAX_SQRT_N; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= MAX_SQRT_N; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }

    for (int nr = 3; nr <= MAX_SQRT_N; nr += 2)
    {
        if (is_prime[nr] == 0)
        {
            primes.emplace_back(nr);
        }
    }
}


void get_prime_fac(LL &a)
{
    // So I suppose this is better than something like
    // 'for (int i = 0; primes[i] * primes[i] <= a; ++i)', because, if you have
    // e.g. a = 10^12, and since we're getting the primes only until sqrt(10^12) = 10^6,
    // the last element of the vector 'primes' will thus be the last prime <= 10^6, which is
    // 999.983. Now, 999.983^2 <= 10^12, so we won't actually exit out of the loop by that time,
    // which means we'll go onto the next iteration, where 'i' will be past the last index of the
    // vector, and thus we'll get undefined behaviour, which resulted on CF in an RTE. To fix cases
    // like that, we'd have to get the total number of primes <= 10^6 (i.e. the number of elements of
    // the vector) and put a condition that 'i' doesn't get past that value, or is equal to it (since
    // we index from 0); now that's not that hard of a fix, but to me it seems much more elegant to
    // just do a C++11 range-based for loop to iterate over all the primes <= 10^6, and "automatically"
    // stop after we get to the vector's last element; we check the condition that the current prime's
    // square must be <= than 'a' simply in the ('for') block itself.
    for (const int &prime : primes)
    {
        if ((LL)prime * prime > a)
        {
            break;
        }
        
        if (a % prime == 0)
        {
            res *= prime;
            while (a % prime == 0)
            {
                a /= prime;
            }
        }
    }

    if (a > 1)
    {
        res *= a;
    }
}


int main()
{
    eratosthenes();

    cin.sync_with_stdio(0);
    
    LL n;
    cin >> n;

    get_prime_fac(n);

    cout << res;
}
