#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("investitie.in");
ofstream cout("investitie.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, M;
    cin >> N >> M;
    vector<int> a(N + 1);
    for (int i = 1; i <= N; ++i)
    {
        cin >> a[i];
    }
    vector<vector<ll>> pref;
    vector<bool> seen(N + 1);
    vector<int> pos_in_cycle(N + 1), cycle_idx(N + 1), cycle_len;
    for (int nr = 1; nr <= N; ++nr)
    {
        if (seen[nr])
        {
            continue;
        }
        cycle_len.emplace_back(0);  // Create a new length "position" for the current (disjoint) cycle.
        pref.emplace_back(vector<ll>());  // Create a new prefix sums vector for the current (disjoint) cycle.
        int aux_nr = nr, cur_pos{};
        static int cur_cycle_idx{};
        do
        {
            ++cycle_len.back();
            cycle_idx[aux_nr] = cur_cycle_idx;
            pos_in_cycle[aux_nr] = cur_pos++;
            pref.back().emplace_back((pref.back().empty() ? 0 : pref.back().back()) + aux_nr);
            seen[aux_nr] = true;
        } while ((aux_nr = a[aux_nr]) ^ nr);
        ++cur_cycle_idx;
    }

    auto get_pref_col_sum = [&](const int col, const int line) -> ll
    {
        const int nr = a[col];
        const int cur_cycle_len = cycle_len[cycle_idx[nr]];
        const auto &cur_pref = pref[cycle_idx[nr]];
        const ll cur_cycle_sum = cur_pref[cur_cycle_len - 1];
        const ll nr_repetitions = line / cur_cycle_len;
        ll ans = cur_cycle_sum * nr_repetitions;
        int cnt_rem = line % cur_cycle_len;
        if (cnt_rem == 0)
        {
            return ans;
        }
        ll rem_sum{};
        if (pos_in_cycle[nr] + cnt_rem - 1 >= cur_cycle_len)
        {
            // In this case, we'll always have 'pos_in_cycle[nr]' >= 1!
            rem_sum += cur_pref[cur_cycle_len - 1] - cur_pref[pos_in_cycle[nr] - 1];
            cnt_rem -= cur_cycle_len - pos_in_cycle[nr];
            rem_sum += cur_pref[cnt_rem - 1];
        }
        else
        {
            rem_sum += cur_pref[pos_in_cycle[nr] + cnt_rem - 1] - (pos_in_cycle[nr] - 1 >= 0 ? cur_pref[pos_in_cycle[nr] - 1] : 0);
        }
        ans += rem_sum;
        return ans;
    };

    auto get_int_col_sum = [&](const int col, const int line1, const int line2) -> ll
    {
        return get_pref_col_sum(col, line2) - get_pref_col_sum(col, line1 - 1);
    };
    
    int Q;
    cin >> Q;
    while (Q--)
    {
        int zi, zf, cl, cr;
        cin >> zi >> zf >> cl >> cr;
        ll ans{};
        for (int col = cl; col <= cr; ++col)
        {
            ans += get_int_col_sum(col, zi, zf);
        }
        cout << ans << "\n";
    }
}
