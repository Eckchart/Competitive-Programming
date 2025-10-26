#include "bits/stdc++.h"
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

        vector<bool> is_drenched(n);
        int last_pancake_idx{};
        while (n--)
        {
            int cream_amount;
            cin >> cream_amount;

            for (int i = last_pancake_idx; ~i && !is_drenched[i] && cream_amount--; is_drenched[i--] = true)
                ;
            ++last_pancake_idx;
        }

        for (const bool state : is_drenched)
        {
            cout << state << " ";
        }
        cout << "\n";
    }
}
