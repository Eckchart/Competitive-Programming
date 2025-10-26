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

    LL p, d;
    cin >> p >> d;

    LL aux = p;
    int nr_suf_9 = 0;
    while (aux % 10 == 9)
    {
        nr_suf_9 += aux % 10 == 9;
        aux /= 10;
    }

    LL res = p;
    for (LL cur_pow = 10; p - p % cur_pow; cur_pow *= 10)
    {
        if (p - p % cur_pow - 1 < p - d)
        {
            break;
        }
        res = p - p % cur_pow - 1;
    }

    LL aux2 = res;
    int nr_suf_9_2 = 0;
    while (aux2 % 10 == 9)
    {
        nr_suf_9_2 += aux2 % 10 == 9;
        aux2 /= 10;
    }

    if (nr_suf_9 >= nr_suf_9_2)
    {
        res = p;
    }
    cout << res;
}
