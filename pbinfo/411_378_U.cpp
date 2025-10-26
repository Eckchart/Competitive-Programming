#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int gcd(int a, int b)
{
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }

    return a;
}


int main()
{
    cin.sync_with_stdio(0);

    int a, b;
    cin >> a >> b;

    int _gcd = gcd(a, b);
    a /= _gcd, b /= _gcd;

    cout << (LL)a * b << " " << _gcd;
}
