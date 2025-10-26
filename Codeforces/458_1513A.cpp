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
        int n, k;
        cin >> n >> k;

        vector<int> res(n, 1);
        res.back() = n;
        for (int i = 1, cur_nr = 3; i < n; i += 2, cur_nr += 2)
        {
            res[i] = cur_nr;
            if (i + 1 >= n)
            {
                break;
            }
            res[i + 1] = cur_nr - 1;
        }

        int cur_nr_peaks{}, i;
        for (i = 1; i + 1 < n && cur_nr_peaks != k; ++i)
        {
            cur_nr_peaks += res[i] > res[i - 1] && res[i] > res[i + 1];
        }
        if (cur_nr_peaks < k)
        {
            cout << "-1\n";
            continue;
        }

        i += !!cur_nr_peaks;
        const int max_nr = *max_element(begin(res), begin(res) + i);
        for (int filling_nr = max_nr + 1; i < n; ++i, ++filling_nr)
        {
            res[i] = filling_nr;
        }

        for (const auto nr : res)
        {
            cout << nr << " ";
        }
        cout << "\n";
    }
}
