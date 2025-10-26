#include <iostream>
#include <bitset>
#include <vector>
#include <set>
using namespace std;
const int SQRT_MAX_NR = 11111110;
bitset<SQRT_MAX_NR + 1> is_prime;
vector<int> primes = {2};
set<pair<int, int>> res;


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
            primes.emplace_back(cand_prime);
        }
    }
}


int main()
{
    eratosthenes();
    
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    for (const int &prime : primes)
    {
        if (prime > n / 2)
        {
            break;
        }
        if (is_prime[n - prime] == 0)
        {
            res.insert({prime, n - prime});
            if (n - prime != prime)
            {
                res.insert({n - prime, prime});
            }
        }
    }

    for (const auto &cur_pair : res)
    {
        cout << cur_pair.first << " " << cur_pair.second << "\n";
    }
}
