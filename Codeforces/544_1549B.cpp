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
// #define LOCAL


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        string enemy, gregor;
        cin >> n >> enemy >> gregor;

        string new_gregor(gregor);
        for (int i = 0; i < n; ++i)
        {
            if (gregor[i] ^ '1')
            {
                continue;
            }
            if (enemy[i] == '0')
            {
                new_gregor[i] = '0';
                continue;
            }
            if (i - 1 >= 0 && enemy[i - 1] == '1')
            {
                enemy[i - 1] = '0';
                new_gregor[i] = '0';
                continue;
            }
            if (i + 1 < n && enemy[i + 1] == '1')
            {
                enemy[i + 1] = '0';
                new_gregor[i] = '0';
                continue;
            }
        }
        int ans{};
        for (int i = 0; i < n; ++i)
        {
            ans += gregor[i] ^ new_gregor[i];
        }
        cout << ans << "\n";
    }
}
