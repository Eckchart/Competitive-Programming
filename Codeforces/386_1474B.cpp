#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_ANS = 3e4, MAX_d = 1e4;
vector<int> primes{2}, ans(MAX_d + 1);
bitset<MAX_ANS + 1> is_prime = move(bitset<MAX_ANS + 1>().set());


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;

    for (int j = 4; j <= MAX_ANS; j += 2)
    {
        is_prime[j] = false;
    }

    int i;
    for (i = 3; i * i <= MAX_ANS; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
            for (int j = i * i; j <= MAX_ANS; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (i += !(i % 2); i <= MAX_ANS; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
        }
    }
}


void precalc()
{
    for (int d = 1; d <= MAX_d; ++d)
    {
        const int nr1 = *upper_bound(begin(primes), end(primes), d);
        ans[d] = nr1 * (*lower_bound(begin(primes), end(primes), nr1 + d));
    }
}


int main()
{
    eratosthenes();
    precalc();
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int d;
        cin >> d;

        cout << ans[d] << '\n';
    }
}
