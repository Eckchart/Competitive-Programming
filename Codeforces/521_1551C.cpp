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

        vector<vector<int>> occs[5];
        for (int i = 0; i < n; ++i)
        {
            static string s;
            cin >> s;
            vector<int> cur_occ(5);
            for (const char chr : s)
            {
                ++cur_occ[chr - 'a'];
            }
            for (int j = 0; j < 5; ++j)
            {
                occs[j].emplace_back(cur_occ);
            }
        }
        int ans{};
        for (int i = 0; i < 5; ++i)
        {
            sort(begin(occs[i]), end(occs[i]), [&](const vector<int> &occ1, const vector<int> &occ2)
            {
                int tot_occs1 = accumulate(begin(occ1), end(occ1), 0);
                int tot_occs2 = accumulate(begin(occ2), end(occ2), 0);
                return occ1[i] - (tot_occs1 - occ1[i]) > occ2[i] - (tot_occs2 - occ2[i]);
            });

            vector<int> cur_occ(5);

            auto add = [&](const vector<int> &to_add) -> void
            {
                for (int j = 0; j < 5; ++j)
                {
                    cur_occ[j] += to_add[j];
                }
            };

            auto is_good = [&](const vector<int> &occ) -> bool
            {
                return occ[i] > accumulate(begin(occ), end(occ), 0) - occ[i];
            };

            int cur_ans{};
            for (const auto &occ : occs[i])
            {
                add(occ);
                if (is_good(cur_occ))
                {
                    ++cur_ans;
                }
                else
                {
                    break;
                }
            }
            ans = max(ans, cur_ans);
        }
        cout << ans << "\n";
    }


#ifdef LOCAL2
    const auto End = chrono::high_resolution_clock::now();
    cerr << "TIME TAKEN: " << setprecision(9) << fixed << chrono::duration<ld>(End - Start).count() << "s.\n";
#endif
}
