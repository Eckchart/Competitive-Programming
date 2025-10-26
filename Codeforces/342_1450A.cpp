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

        int nr_us = 0;
        for (const char chr : s)
        {
            if (chr == 'u')
            {
                ++nr_us;
            }
            else
            {
                cout << chr;
            }
        }
        while (nr_us--)
        {
            cout << "u";
        }
        cout << "\n";
    }
}
