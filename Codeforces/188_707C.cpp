#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    LL n;
    cin >> n;

    if (n < 3)
    {
        cout << "-1";
    }
    else if (n % 2)
    {
        cout << (n * n + 1) / 2 << " " << (n * n - 1) / 2;
    }
    else
    {
        // Not hard to see that if 'n' is even, then 'n * n' is divisible
        // by 4 (since if 'n' is even, that means there is at least one '2'
        // in its prime factorisation, and squaring the whole number means that
        // all the numbers' powers in its prime factorisation get multiplied by 2;
        // since 'n' has to have at least one '2' in its prime factorisation to be even,
        // whose minimum power is 1, squaring 'n' makes the power of 2 in 'n's prime
        // factorisation *at least* 2 (i.e. it makes it 4, thus the resulting square
        // number being divisible by 4)).
        cout << (n * n) / 4 + 1 << " " << (n * n) / 4 - 1;
    }
}
