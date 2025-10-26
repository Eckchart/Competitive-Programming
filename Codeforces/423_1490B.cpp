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

        vector<int> nrs(n);
        int occ[3]{};
        for (int &nr : nrs)
        {
            cin >> nr;

            ++occ[nr %= 3];
        }

        int res{}, arr[]{0, 1, 2};
        do
        {
            for (const int rem : arr)
            {
                if (occ[rem] > n / 3)
                {
                    const int diff = occ[rem] - n / 3;
                    occ[rem] = n / 3;
                    occ[(rem + 1) % 3] += diff;
                    res += diff;
                }
            }
        } while (next_permutation(arr, arr + 3));

        cout << res << "\n";
    }
}
