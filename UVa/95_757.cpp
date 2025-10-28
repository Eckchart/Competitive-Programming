#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


// Greedy approach. Time complexity: O(n^2 * k * log2(n)), or something like that.


struct Lake
{
    // nr_exp_fish -> nr_expected_fish.
    int nr_exp_fish, lake_nr;

    inline bool operator()(const Lake &lhs, const Lake &rhs)
    {
        // Lake with highest nr. of expected fish is at the top.
        // If there are (at least) 2 lakes which currently yield the same, maximum amount
        // of fish, we choose the one with the smaller index, because it is requested
        // that the time spent at each lake is maximum, beginning with the first lake
        // (i.e. the first lake is to be maximised first, then the 2nd, then the 3rd etc.)
        // until lake 'n', as long as the resulting answer remains the same, obviously.
        if (lhs.nr_exp_fish == rhs.nr_exp_fish)
        {
            // Since 'std::priority_queue' orders things the inverse way basically,
            // we use '>' instead of '<' if we want the lake with the lower number
            // to be "closer" to the top of the priority queue.
            return lhs.lake_nr > rhs.lake_nr;
        }
        return lhs.nr_exp_fish < rhs.nr_exp_fish;
    }
};


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    bool newline = 0;
    while (cin >> n, n)
    {
        int h;
        cin >> h;

        // Number of 5-minute intervals available (i.e. we treat 5 minutes as the unit of time).
        h *= 12;  // Or 'h = h * 60 / 5'.

        // t[i] -> time spent walking to get to the i-th lake.
        vector<int> f(n + 1), d(n + 1), t(n);
        for (int i = 1; i <= n; ++i)
        {
            cin >> f[i];
        }
        for (int i = 1; i <= n; ++i)
        {
            cin >> d[i];
        }
        for (int i = 1; i < n; ++i)
        {
            cin >> t[i];

            t[i] += t[i - 1];
        }

        // It seems that I do need to allocate 'n + 1' positions for this, otherwise I get RTE
        // (at least on vjudge).
        vector<int> res_times_spent(n + 1);
        // Initialised to -1 for the case when the total result is 0 (and no, it doesn't really
        // work if you just use '>=' instead of '>', see this same test), e.g.:
        /* 4
         * 4
         * 0 0 0 0
         * 0 0 0 0
         * 2 3 4
         */
        int max_total_fish = -1;
        for (int cur_end_lake = 1; cur_end_lake <= n; ++cur_end_lake)
        {
            priority_queue<Lake, vector<Lake>, Lake> lakes;
            for (int lake = 1; lake <= cur_end_lake; ++lake)
            {
                lakes.push({f[lake], lake});
            }

            int time_rem = h - t[cur_end_lake - 1], cur_total_fish = 0;
            vector<int> cur_times_spent(n + 1);
            while (time_rem > 0 && lakes.top().nr_exp_fish > 0)
            {
                Lake cur_opt_lake = lakes.top();
                lakes.pop();

                cur_times_spent[cur_opt_lake.lake_nr] += 5;
                cur_total_fish += cur_opt_lake.nr_exp_fish;
                cur_opt_lake.nr_exp_fish -= d[cur_opt_lake.lake_nr];
                lakes.emplace(cur_opt_lake);

                --time_rem;
            }
            if (time_rem > 0)
            {
                // If we have any time remaining, we should just
                // use it to maximise the time spent at lake 1.
                cur_times_spent[1] += time_rem * 5;
            }

            if (cur_total_fish > max_total_fish)
            {
                max_total_fish = cur_total_fish;
                res_times_spent = cur_times_spent;
            }
        }

        // The output for the current test:

        if (newline)
        {
            cout << "\n";
        }
        newline |= 1;

        for (int lake = 1; lake < n; ++lake)
        {
            cout << res_times_spent[lake] << ", ";
        }
        cout << res_times_spent[n] << "\nNumber of fish expected: " << max_total_fish << "\n";
    }
}
