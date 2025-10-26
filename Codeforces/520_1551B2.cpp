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
// #define LOCAL
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
// #define LOCAL2
#ifdef LOCAL2
    const auto Start = chrono::high_resolution_clock::now();
#endif


    int t;
    cin >> t;
    while (t--)
    {
        int n, k;
        cin >> n >> k;

        map<int, int> occ;
        map<int, vector<int>> idxs;
        vector<int> nrs(n);
        for (int i = 0; i < n; ++i)
        {
            cin >> nrs[i];
            ++occ[nrs[i]];
            idxs[nrs[i]].emplace_back(i);
        }
        sort(begin(nrs), end(nrs));
        nrs.erase(unique(begin(nrs), end(nrs)), end(nrs));

        priority_queue<pi, vector<pi>, greater<pi>> cnt_cols;
        for (int i = 0; i < k; ++i)
        {
            cnt_cols.emplace(0, i + 1);
        }
        vector<int> res(n), nr_cols_type(k + 1);
        for (const int nr : nrs)
        {
            for (int i = 0; i < k && !idxs[nr].empty(); ++i, idxs[nr].pop_back())
            {
                ++nr_cols_type[res[idxs[nr].back()] = cnt_cols.top().second];
                cnt_cols.emplace(cnt_cols.top().first + 1, cnt_cols.top().second);
                cnt_cols.pop();
            }
        }
        const int tot_nr_cols = cnt_cols.top().first;
        for (const int col : res)
        {
            if (nr_cols_type[col] == tot_nr_cols)
            {
                cout << col << " ";
            }
            else
            {
                cout << "0 ";
                --nr_cols_type[col];
            }
        }
        cout << "\n";
    }


#ifdef LOCAL2
    const auto End = chrono::high_resolution_clock::now();
    cerr << "TIME TAKEN: " << setprecision(9) << fixed << chrono::duration<ld>(End - Start).count() << "s.\n";
#endif
}
