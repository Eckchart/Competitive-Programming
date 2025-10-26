#include <iostream>
using namespace std;
using LL = long long;
const int M = 1e9 + 7;


int mod_exp(LL a, int b)
{
    LL res = 1;
    while (b)
    {
        if (b % 2)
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
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    cout << (mod_exp(3, 3 * n) - mod_exp(7, n) + M) % M;
}