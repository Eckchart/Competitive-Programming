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
        int n;
        cin >> n;

        for (int i = 0; i < n; ++i)
        {
            int useless;
            cin >> useless;
        }

        cout << 3 * n << "\n";
        for (int i = 1; i + 1 <= n; i += 2)
        {
            cout << "1 " << i << " " << i + 1 << "\n";
            cout << "2 " << i << " " << i + 1 << "\n";
            cout << "2 " << i << " " << i + 1 << "\n";
            cout << "1 " << i << " " << i + 1 << "\n";
            cout << "2 " << i << " " << i + 1 << "\n";
            cout << "2 " << i << " " << i + 1 << "\n";
        }
    }
}
