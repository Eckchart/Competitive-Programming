#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int xa, ya, xb, yb, xf, yf;
        cin >> xa >> ya >> xb >> yb >> xf >> yf;

        if (xa == xb)
        {
            if (xf == xa && min(ya, yb) <= yf && yf <= max(ya, yb))
            {
                cout << 2 + abs(ya - yb) << '\n';
            }
            else
            {
                cout << abs(ya - yb) << "\n";
            }
        }
        else if (ya == yb)
        {
            if (yf == ya && min(xa, xb) <= xf && xf <= max(xa, xb))
            {
                cout << 2 + abs(xa - xb) << "\n";
            }
            else
            {
                cout << abs(xa - xb) << "\n";
            }
        }
        else
        {
            cout << abs(xa - xb) + abs(ya - yb) << "\n";
        }
    }
}
