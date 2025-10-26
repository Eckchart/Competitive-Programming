#include <iostream>
using namespace std;
using UL = unsigned long;
using ULL = unsigned long long;
const UL M = 100019;
const UL MAX_SIZE = 1E5;
ULL n, p;
ULL res;
ULL fact[MAX_SIZE + 1];


void pre_calc()
{
    fact[0] = 1;
    for (ULL nr = 1; nr <= n; ++nr)
    {
        fact[nr] = (fact[nr - 1] * nr) % M;
    }
}


ULL mod_exp(ULL a, ULL b)
{
    ULL res = 1;
    while (b != 0)
    {
        if (b % 2 != 0)
        {
            res = (res * a) % M;
        }
        a = (a * a) % M;
        b /= 2;
    }
    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> p;
    pre_calc();

    if (n % p == 0)
    {
        res = mod_exp(fact[n / p], p);
    }
    else if ((n + 1) % p == 0)
    {
        res = (mod_exp(fact[(n + 1) / p], p - 1) * fact[n / p]) % M;
    }

    cout << res;
}



// ID: #1012.