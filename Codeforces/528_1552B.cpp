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
        int n;
        cin >> n;

        vector<pair<vector<int>, int>> r(n);
        for (int i = 0; i < n; ++i)
        {
            r[i].first.resize(5);
            r[i].second = i;
            for (int j = 0; j < 5; ++j)
            {
                cin >> r[i].first[j];
            }
        }
        sort(begin(r), end(r), [&](const pair<vector<int>, int> &a1, const pair<vector<int>, int> &a2)
        {
            for (int i = 0; i + 2 < 5; ++i)
            {
                for (int j = i + 1; j + 1 < 5; ++j)
                {
                    for (int k = j + 1; k < 5; ++k)
                    {
                        if (a1.first[i] < a2.first[i] && a1.first[j] < a2.first[j] && a1.first[k] < a2.first[k])
                        {
                            return true;
                        }
                    }
                }
            }
            return false;
        });


        bool all_cond{true};
        for (int q = 1; q < n && all_cond; ++q)
        {
            bool cur_cond{false};
            for (int i = 0; i + 2 < 5 && !cur_cond; ++i)
            {
                for (int j = i + 1; j + 1 < 5 && !cur_cond; ++j)
                {
                    for (int k = j + 1; k < 5 && !cur_cond; ++k)
                    {
                        cur_cond |= r.front().first[i] < r[q].first[i] && r.front().first[j] < r[q].first[j] && r.front().first[k] < r[q].first[k];
                    }
                }
            }
            all_cond &= cur_cond;
        }

        if (!all_cond)
        {
            cout << "-1\n";
        }
        else
        {
            cout << r.front().second + 1 << "\n";
        }
    }

#ifdef LOCAL2
    const auto End = chrono::high_resolution_clock::now();
    cerr << "TIME TAKEN: " << setprecision(9) << fixed << chrono::duration<ld>(End - Start).count() << "s.\n";
#endif
}

