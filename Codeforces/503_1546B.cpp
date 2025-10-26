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
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, m;
        cin >> n >> m;

        vector<string> orig_strs(n);
        for (auto &orig_str : orig_strs)
        {
            cin >> orig_str;
        }
        vector<string> new_strs(n - 1);
        vector<unordered_set<char>> digs_at_pos(m);
        for (auto &new_str : new_strs)
        {
            cin >> new_str;
            for (int i = 0; i < m; ++i)
            {
                digs_at_pos[i].emplace(new_str[i]);
            }
        }

        string res(m, '>');
        for (const string &orig_str : orig_strs)
        {
            bool none_found{true};
            for (int i = 0; i < m; ++i)
            {
                none_found &= !digs_at_pos[i].count(orig_str[i]);
            }
            if (none_found)
            {
                res = orig_str;
                break;
            }
        }

        cout << res << endl;
    }
}
