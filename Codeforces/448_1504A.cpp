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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        string s;
        cin >> s;
        const int len = s.size();

        if (s == string(len, 'a'))
        {
            cout << "NO\n";
        }
        else
        {
            cout << "YES\n";
            for (int i = 0; i < len; ++i)
            {
                if (s[len - 1 - i] != 'a')
                {
                    cout << s.substr(0, i) + "a" + s.substr(i, len - i) + "\n";
                    break;
                }
            }
        }
    }
}
