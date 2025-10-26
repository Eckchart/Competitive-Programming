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
        cin >> n;

        vector<ll> d(2 * n + 1);
        for (int i = 1; i <= 2 * n; ++i)
        {
            cin >> d[i];
        }

        vector<ll> a(2 * n + 1);
        ll sum_so_far{};
        bool is_good{true};
        for (int i = 1; i <= 2 * n; ++i)
        {
            if (i == n + 1)
            {
                if (d[i] % 2)
                {
                    is_good = false;
                    break;
                }

                a[i] = d[i] + 2 * sum_so_far;
                printf("a[%d]: %d\n", i, a[i]);
                sum_so_far += a[i];
                continue;
            }
            if ((d[i] + 2 * sum_so_far) % (2 * (i - 1 - n)))
            {
                is_good = false;
                break;
            }

            a[i] = (d[i] + 2 * sum_so_far) / (2 * (i - 1 - n));
            printf("a[%d]: %d\n", i, a[i]);
            
            sum_so_far += a[i];
        }

        cout << (is_good ? "yEs\n" : "No\n");
    }
}
