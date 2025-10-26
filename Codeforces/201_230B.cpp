#include <iostream>
#include <cmath>
#include <bitset>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_SQRT_NR = 1e6;
bitset<MAX_SQRT_NR + 1> is_prime = move(bitset<MAX_SQRT_NR + 1>().set());


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;
    for (int j = 4; j <= MAX_SQRT_NR; j += 2)
    {
        is_prime[j] = false;
    }

    for (int i = 3; i * i <= MAX_SQRT_NR; i += 2)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j <= MAX_SQRT_NR; j += i)
            {
                is_prime[j] = false;
            }
        }
    }
}


int main()
{
    eratosthenes();

    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    while (n--)
    {
        LL x;
        cin >> x;

        if (sqrt(x) == floor(sqrt(x)) && is_prime[floor(sqrt(x))])
        {
            cout << "YES\n";
        }
        else
        {
            cout << "NO\n";
        }
    }
}
