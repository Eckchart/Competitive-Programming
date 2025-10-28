#include <iostream>
using namespace std;


int mod_exp(int &a, int &b, const int &M)
{
    int res = 1;
    a %= M;

    while (b)
    {
        if (b & 1)
        {
            res = (res * a) % M;
        }
        a = (a * a) % M;
        b >>= 1;
    }

    return res;
}


int main()
{
    cin.sync_with_stdio(0);

    int B, P, M;
    while (cin >> B >> P >> M)
    {
        cout << mod_exp(B, P, M) << "\n";
    }
}


// Note: this is just doing modular (and fast) exponentiation (i.e. (a ^ b) % M) for
// 0 <= a, b < 2^31 and 1 <= M <= 46.340.
