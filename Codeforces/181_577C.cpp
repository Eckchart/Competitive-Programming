#include <iostream>
#include <bitset>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NR = 1e3;
bitset<MAX_NR + 1> is_prime;
vector<int> primes = {2};


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;
    
    for (int i = 2; i * i <= MAX_NR; ++i)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= MAX_NR; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }

    for (int nr = 3; nr <= MAX_NR; nr += 2)
    {
        if (is_prime[nr] == 0)
        {
            primes.emplace_back(nr);
        }
    }
}


int main()
{
    eratosthenes();
    
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    vector<int> res;
    for (int i = 0; primes[i] <= n; ++i)
    {
        res.emplace_back(primes[i]);

        for (int cur_pow = primes[i] * primes[i]; cur_pow <= n; cur_pow *= primes[i])
        {
            res.emplace_back(cur_pow);
        }
    }

    cout << res.size() << "\n";
    for (const int &nr : res)
    {
        cout << nr << " ";
    }
}
