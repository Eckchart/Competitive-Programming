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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        string a, b;
        cin >> n >> a >> b;

        const int nr_0s_a = count(begin(a), end(a), '0');
        const int nr_1s_a = n - nr_0s_a;
        const int nr_0s_b = count(begin(b), end(b), '0');
        const int nr_1s_b = n - nr_0s_b;

        if (nr_0s_a != nr_0s_b && nr_0s_a != nr_1s_b)
        {
            cout << "NO\n";
        }
        else
        {
            vector<int> pref0_a(n);
            for (int i = 0; i < n; ++i)
            {
                pref0_a[i] = (i ? pref0_a[i - 1] : 0) + (a[i] == '0');
            }
            int i;
            bool swapped{false}, have_sol{true};
            for (i = n - 1; ~i && have_sol; --i)
            {
                const int cur_chr = a[i] ^ swapped;
                if (cur_chr != b[i])
                {
                    if (2 * pref0_a[i] != i + 1)
                    {
                        have_sol = false;
                    }
                    else
                    {
                        swapped ^= 1;
                    }
                }
            }

            cout << (have_sol ? "YEs\n" : "nO\n");
        }
    }
}
