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
const ull lim = (1ull << 63) - 1 + (1ull << 63);


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;

    while (n--)
    {
        int m;
        cin >> m;

        ull res{};
        bool overflow{false};
        while (m--)
        {
            ull a, b;
            cin >> a >> b;

            if (overflow)
            {
                continue;
            }
            if (a == 0)
            {
                continue;
            }
            if (b == 0)
            {
                if (res <= lim - 1)
                {
                    ++res;
                }
                else
                {
                    overflow = true;
                }
            }
            else
            {
                ull cur_pow_res{1};
                while (b--)
                {
                    if (cur_pow_res <= lim / a)
                    {
                        cur_pow_res *= a;
                    }
                    else
                    {
                        overflow = true;
                        break;
                    }
                }
                if (res <= lim - cur_pow_res)
                {
                    res += cur_pow_res;
                }
                else
                {
                    overflow = true;
                }
            }
        }

        cout << (overflow ? "Overflow!" : to_string(res)) << "\n";
    }
}
