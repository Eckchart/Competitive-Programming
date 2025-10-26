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

        vector<int> perm(n);
        iota(begin(perm), end(perm), 1);
        if (n & 1)
        {
            int i;
            for (i = 0; i + 4 < n; i += 2)
            {
                swap(perm[i], perm[i + 1]);
            }
            rotate(begin(perm) + i, begin(perm) + i + 1, end(perm));
        }
        else
        {
            for (int i = 0; i + 1 < n; i += 2)
            {
                swap(perm[i], perm[i + 1]);
            }
        }

        for (const int nr : perm)
        {
            cout << nr << " ";
        }
        cout << "\n";
    }
}
