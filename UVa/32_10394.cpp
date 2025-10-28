#include <iostream>
#include <bitset>
#include <vector>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
// I.e. 2 * 10^7 is an upper bound for the primes we need.
const int MAX_PRIME = 2e7;
vector<pii> twin_primes = {{3, 5}, {5, 7}};
bitset<MAX_PRIME + 1> is_prime;


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;
    
    for (int j = 4; j <= MAX_PRIME; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= MAX_PRIME; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= MAX_PRIME; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }

    for (int nr = 11; nr <= MAX_PRIME; nr += 2)
    {
        if (is_prime[nr] == 0 && is_prime[nr + 2] == 0)
        {
            twin_primes.push_back({nr, nr + 2});
            nr += 2;
        }
        else if (is_prime[nr + 2] == 1)
        {
            nr += 2;
        }
    }
}


int main()
{
    eratosthenes();
    
    cin.sync_with_stdio(0);

    int S;
    while (cin >> S)
    {
        cout << "(" << twin_primes[S - 1].first << ", " << twin_primes[S - 1].second << ")\n";
    }
}
