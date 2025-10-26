#include "bits/stdc++.h"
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
        const int len = s.size();
        if (len == 1)
        {
            cout << "0\n";
            continue;
        }

        for (int i = 0; i + 2 < len; ++i)
        {
            if (s[i] == '#')
            {
                continue;
            }

            if (s[i] == s[i + 1])
            {
                s[i + 1] = '#';
            }
            if (s[i] == s[i + 2])
            {
                s[i + 2] = '#';
            }
        }

        cout << count(begin(s), end(s), '#') + (s[len - 2] == s[len - 1] && s[len - 2] != '#') << "\n";
    }
}


// Greedy solution...
