#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


LL nr_steps_gcd(LL &a, LL &b)
{
    LL res = 0;
    while (b)
    {
        res += a / b;
        LL aux = b;
        b = a % b;
        a = aux;
    }
    return res;
}


int main()
{
    cin.sync_with_stdio(0);

    LL a, b;
    cin >> a >> b;

    cout << nr_steps_gcd(a, b);
}
