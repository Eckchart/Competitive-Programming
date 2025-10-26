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
        string s;
        cin >> n >> m >> s;

        deque<int> idx_ones;
        for (int i = 0; i < n; ++i)
        {
            if (s[i] == '1')
            {
                idx_ones.emplace_back(i);
            }
        }
        if (idx_ones.empty())
        {
            cout << s + "\n";
            continue;
        }

        for (int j = idx_ones.front() - 1, cnt{m}; ~j && cnt; s[j--] = '1', --cnt)
            ;
        for (int j = idx_ones.back() + 1, cnt{m}; j < n && cnt; s[j++] = '1', --cnt)
            ;
        for (int i = 0, len = idx_ones.size(); i + 1 < len; ++i)
        {
            const int nr_elems = idx_ones[i] + idx_ones[i + 1] - 1;
            for (int j = idx_ones[i] + 1, cnt{m}; j < idx_ones[i + 1] && cnt; s[j++] = '1', --cnt)
                ;
            for (int j = idx_ones[i + 1] - 1, cnt{m}; j > idx_ones[i] && cnt; s[j--] = '1', --cnt)
                ;
            if (nr_elems & 1)
            {
                s[(idx_ones[i] + idx_ones[i + 1]) / 2] = '0';
            }
        }

        cout << s + "\n";
    }
}
