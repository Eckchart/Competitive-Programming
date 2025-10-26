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
        int w, h, n;
        cin >> w >> h >> n;

        int nr_w{}, nr_h{};
        while (w % 2 == 0)
        {
            w /= 2;
            ++nr_w;
        }
        while (h % 2 == 0)
        {
            h /= 2;
            ++nr_h;
        }

        ll res{1};
        for (; nr_w-- && res < n; res *= 2)
            ;
        for (; nr_h-- && res < n; res *= 2)
            ;

        cout << (res < n ? "NO\n" : "YES\n");
    }
}
