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
        int len = s.size();
        if (len & 1)
        {
            cout << "NO\n";
            continue;
        }

        int idx_left, idx_right;
        for (int i = 0; i < len; ++i)
        {
            if (s[i] == '(')
            {
                idx_left = i;
            }
            else if (s[i] == ')')
            {
                idx_right = i;
            }
        }

        if (idx_right < idx_left)
        {
            if (idx_right == 0 || idx_left == len - 1)
            {
                cout << "NO\n";
            }
            else
            {
                cout << "YES\n";
            }
        }
        else
        {
            cout << "YES\n";
        }
    }
}
