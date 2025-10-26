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
        int n, m;
        cin >> n >> m;

        bitset<101> was_enc;
        while (n--)
        {
            int nr;
            cin >> nr;

            was_enc[nr] = 1;
        }

        int res = 0;
        while (m--)
        {
            int nr;
            cin >> nr;

            res += was_enc[nr];
        }

        cout << res << "\n";
    }
}
