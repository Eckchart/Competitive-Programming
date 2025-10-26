#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


inline LL my_mod(const LL &a, const int &m)
{
    return (a % m + m) % m;
}


int mod_exp(int a, int b, const int &m)
{
    int res = 1;
    while (b)
    {
        if (b % 2)
        {
            res = my_mod((LL)res * a, m);
        }
        a = my_mod((LL)a * a, m);
        b /= 2;
    }
    return res;
}


int main()
{
    cin.sync_with_stdio(0);

    int n, m;
    cin >> n >> m;

    cout << my_mod(mod_exp(3, n, m) - 1, m);
}
