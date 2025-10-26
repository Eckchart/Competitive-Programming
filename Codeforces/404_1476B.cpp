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


// Compare 'a / b' vs. 'c / d'.
int cmp(const ll a, const ll b, const ll c, const ll d)
{
    if (a * d > b * c)
    {
        return 1;
    }
    if (a * d == b * c)
    {
        return 0;
    }
    return -1;
}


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

        vector<int> nrs(n);
        for (int &nr : nrs)
        {
            cin >> nr;
        }
        
        ll pref_so_far{nrs.front()};
        for (int i = 1; i < n; ++i)
        {
            if (cmp(nrs[i], pref_so_far, k, 100) == 1)
            {
                pref_so_far += (100ll * nrs[i] - k * pref_so_far + k - 1) / k;
            }

            pref_so_far += nrs[i];
        }

        cout << pref_so_far - accumulate(begin(nrs), end(nrs), 0ll) << "\n";
    }
}
