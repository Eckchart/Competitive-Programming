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
const int MAX_N = 1e5, MAX_M = 1e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, m;
        cin >> n >> m;

        static vector<int> a(MAX_N), b(MAX_N);
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
        }
        for (int i = 0; i < n; ++i)
        {
            cin >> b[i];
        }
        static vector<int> c(MAX_M);
        for (int i = 0; i < m; ++i)
        {
            cin >> c[i];
        }

        const auto pos = find(begin(b), begin(b) + n, c[m - 1]);
        if (pos == begin(b) + n)
        {
            cout << "NO\n";
            continue;
        }
        int idx_plank_of_last_painter_color = pos - begin(b) + 1;
        vector<vector<int>> need_color(n + 1);
        for (int i = 0; i < n; ++i)
        {
            if (a[i] != b[i])
            {
                need_color[b[i]].emplace_back(i + 1);
            }
        }

        vector<int> res;
        for (int j = 0; j < m; ++j)
        {
            if (!need_color[c[j]].empty())
            {
                res.emplace_back(j == m - 1 ? idx_plank_of_last_painter_color = need_color[c[j]].back() : need_color[c[j]].back());
                need_color[c[j]].pop_back();
            }
            else
            {
                res.emplace_back(-1);
            }
        }

        bool found_sol{true};
        for (int i = 0; i < n && found_sol; ++i)
        {
            found_sol &= need_color[b[i]].empty();
        }

        if (!found_sol)
        {
            cout << "NO\n";
        }
        else
        {
            cout << "YES\n";
            for (const int plank_idx : res)
            {
                cout << (plank_idx == -1 ? idx_plank_of_last_painter_color : plank_idx) << " ";
            }
            cout << "\n";
        }
    }
}
