#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int M = 1e9 + 7;


inline int my_mod(const LL &a, const int &m = M)
{
    return (a % m + m) % m;
}


int main()
{
    cin.sync_with_stdio(0);

    int x, y, n;
    cin >> x >> y >> n;
    --n;

    int res;
    switch (n % 6)
    {
    case 0:
        res = x;
        break;
    case 1:
        res = y;
        break;
    case 2:
        res = y - x;
        break;
    case 3:
        res = -x;
        break;
    case 4:
        res = -y;
        break;

    default:
        res = x - y;
    }

    cout << my_mod(res);
}
