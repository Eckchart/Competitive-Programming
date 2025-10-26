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
int n;
vector<int> a, res_depth;


void solve(const int left, const int right, const int depth)
{
    if (left > right)
    {
        return;
    }

    int max_sep_idx{-1};
    for (int i = left; i <= right; ++i)
    {
        if (max_sep_idx == -1 || a[i] > a[max_sep_idx])
        {
            max_sep_idx = i;
        }
    }
    res_depth[max_sep_idx] = depth;

    solve(left, max_sep_idx - 1, depth + 1);
    solve(max_sep_idx + 1, right, depth + 1);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        cin >> n;

        a.resize(n);
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
        }

        res_depth.resize(n);
        solve(0, n - 1, 0);

        for (const int nr : res_depth)
        {
            cout << nr << " ";
        }
        cout << "\n";
    }
}
