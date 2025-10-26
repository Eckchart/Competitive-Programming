#include <bits/stdc++.h>
#include <cassert>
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
        string s;
        cin >> s;

        bool alice{true};
        for (char &chr : s)
        {
            if (alice)
            {
                chr = chr == 'a' ? 'b' : 'a';
            }
            else
            {
                chr = chr == 'z' ? 'y' : 'z';
            }
            alice ^= 1;
        }

        cout << s + "\n";
    }
}
