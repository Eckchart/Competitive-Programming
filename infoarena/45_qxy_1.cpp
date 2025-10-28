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
const int MAX_N = 1e4, MAX_UB = 1e3;


int main()
{
    ifstream cin("qxy.in");
    ofstream cout("qxy.out");

    int n;
    cin >> n;

    vector<int> arr(n);
    for (auto &nr : arr)
    {
        cin >> nr;
    }

    int Q;
    cin >> Q;

    struct Event
    {
        // LB - lower bound;
        // UB - upper bound.
        int LB, UB, sign, sol_idx;
    };

    vector<Event> events[MAX_N];
    for (int idx = 0; idx < Q; ++idx)
    {
        int i, j, x, y;
        cin >> i >> j >> x >> y;
        --i, --j;

        if (i)
        {
            events[i - 1].push_back({x, y, -1, idx});
        }
        events[j].push_back({x, y, 1, idx});
    }

    vector<int> res(Q), cnt_nrs_leq(MAX_UB + 1);
    for (int cur_arr_pos{}; cur_arr_pos < n; ++cur_arr_pos)
    {
        // Doing this manually is a tad faster (seemingly, at least for the testcases of this problem) than the/an STL variant:
        /* transform(begin(cnt_nrs_leq) + arr[cur_arr_pos], end(cnt_nrs_leq), begin(cnt_nrs_leq) + arr[cur_arr_pos], [](const int nr)
         * {
         *     return nr + 1;
         * });
         */
        for (int UB = arr[cur_arr_pos]; UB <= MAX_UB; ++UB)
        {
            ++cnt_nrs_leq[UB];
        }
        
        for (const Event &event : events[cur_arr_pos])
        {
            res[event.sol_idx] += event.sign * (cnt_nrs_leq[event.UB] - (event.LB ? cnt_nrs_leq[event.LB - 1] : 0));
        }
    }

    for (const int qroqnroqn : res)
    {
        cout << qroqnroqn << "\n";
    }
}
