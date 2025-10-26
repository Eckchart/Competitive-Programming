#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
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
        int n;
        string s;
        cin >> n >> s;

        int i;
        for (i = n - 1; ~i && s[i] == ')'; --i)
            ;
        if (n > 2 * (i + 1))
        {
            cout << "yEs\n";
        }
        else
        {
            cout << "nO\n";
        }
    }
}
