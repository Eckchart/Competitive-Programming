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

    string s;
    cin >> s;
    int len = s.size();

    for (int i = 0; i + 1 < len; ++i)
    {
        // END
        for ( ; i + 1 < len && !(s[i] == 'a' && s[i + 1] == 'b'); ++i, cout << "0 ")
            ;
        if (i + 1 < len)
        {
            cout << "1 ";
        }

        // BEG - 1
        for (++i; i + 1 < len && !(s[i] == 'b' && s[i + 1] == 'a'); ++i, cout << "0 ")
            ;
        if (i + 1 < len)
        {
            cout << "1 ";
        }
    }
    cout << (s.back() == 'a' ? "1" : "0");
}
