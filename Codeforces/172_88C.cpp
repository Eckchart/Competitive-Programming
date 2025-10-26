#include <iostream>
#include <algorithm>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


LL lcm(int a, int b)
{
    LL prod = (LL)a * b;
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }

    return prod / a;
}


int main()
{
    cin.sync_with_stdio(0);

    int a, b;
    cin >> a >> b;

    LL period = lcm(a, b);
    if (a < b)
    {
        LL dasha_cnt = period / a - 1, masha_cnt = period / b;

        if (dasha_cnt > masha_cnt)
        {
            cout << "Dasha";
        }
        else if (dasha_cnt < masha_cnt)
        {
            cout << "Masha";
        }
        else
        {
            cout << "Equal";
        }
    }
    else
    {
        LL dasha_cnt = period / a, masha_cnt = period / b - 1;

        if (dasha_cnt > masha_cnt)
        {
            cout << "Dasha";
        }
        else if (dasha_cnt < masha_cnt)
        {
            cout << "Masha";
        }
        else
        {
            cout << "Equal";
        }
    }
}