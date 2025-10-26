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
        int n;
        string b;
        cin >> n >> b;

        string a(n, '1');
        char last_dig = a[0] + b[0] - '0';
        for (int i = 1; i < n; ++i)
        {
            if (b[i] == '0')
            {
                if (last_dig == '1')
                {
                    a[i] = '0';
                }
                else
                {
                    a[i] = '1';
                }
            }
            else  // b[i] == '1'
            {
                if (last_dig == '2')
                {
                    a[i] = '0';
                }
                else
                {
                    a[i] = '1';
                }
            }
            last_dig = a[i] + b[i] - '0';
        }

        cout << a + "\n";
    }
}
