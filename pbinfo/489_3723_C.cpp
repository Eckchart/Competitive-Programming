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
const int MAX_K = 2e1, M = 1e9 + 7;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int P, T;
    cin >> P >> T;

    while (T--)
    {
        int N, K;
        cin >> N >> K;

        vector<bitset<MAX_K>> days(N);
        for (auto &day : days)
        {
            cin >> day;
        }

        // O(K).
        auto update = [&](const bitset<MAX_K> &day, vector<int> &cur_interval_coffee_occ, const int add_val) -> void
        {
            for (int pos = 0; pos < K; ++pos)
            {
                if (day[pos] == 0)
                {
                    continue;
                }
                cur_interval_coffee_occ[K - 1 - pos] += add_val;
            }
        };

        // right_valid[i] = 'j', where [i, j] is an interval which forms a valid package, and 'j'
        // is minimal (as small as possible), but of course, it'll always be the case that j >= i.
        vector<int> right_valid(N, -1), cur_interval_coffee_occ(K);
        // O(N * K).
        int left, right;
        for (left = right = N - 1, update(days[N - 1], cur_interval_coffee_occ, 1);
             !all_of(begin(cur_interval_coffee_occ), end(cur_interval_coffee_occ), [](const int coffee_occ) { return coffee_occ >= 1; });
             update(days[--left], cur_interval_coffee_occ, 1))
             ;
        for ( ; ~left; --left)
        {
            for ( ;
                 right >= left && all_of(begin(cur_interval_coffee_occ), end(cur_interval_coffee_occ), [](const int coffee_occ) { return coffee_occ >= 1; });
                 update(days[right--], cur_interval_coffee_occ, -1))
                ;
            update(days[++right], cur_interval_coffee_occ, 1);
            right_valid[left] = right;
            if (left - 1 >= 0)
            {
                update(days[left - 1], cur_interval_coffee_occ, 1);
            }
        }

        // max_nr_valid_packages[i] = maximum number of valid coffee packages we can make
        // using *ONLY* packages in the interval [i, N].
        vector<int> max_nr_valid_packages(N);
        int i;
        for (i = N - 1; right_valid[i] == -1; --i)
            ;
        for ( ; ~i; --i)
        {
            max_nr_valid_packages[i] = 1 + (right_valid[i] + 1 < N ? max_nr_valid_packages[right_valid[i] + 1] : 0);
        }

        if (P == 1)
        {
            cout << max_nr_valid_packages[0] << "\n";
            continue;
        }

        static auto mod = [](const ll a) -> ll
        {
            return (a % M + M) % M;
        };

        vector<ll> suf_sum(N, 1);

        auto get_range_sum = [&](const int left, const int right) -> ll
        {
                /* assert(0 <= left && left <= right && right < N); */
            return mod(suf_sum[left] - (right + 1 < N ? suf_sum[right + 1] : 0));
        };

        vector<ll> dp(N, 1);
        for (i = N - 2; ~i && max_nr_valid_packages[i] <= 1; suf_sum[i] = mod(1 + suf_sum[i + 1]), --i)
            ;
        for ( ; ~i; --i)
        {
            // Maybe do it with two pointers here as well, instead of binary search, sometime, so that the total
            // complexity will be O(N * K + N) = O(N * (K + 1)) = O(N * K), instead of O(N * K + N * log2(N)) = O(N * (K + log2(N))).
            // dp_update_range[i].first = first nr. (from left-to-right) (call it 'x') in the 'max_nr_valid_packages' array, s.t. x <= 'max_nr_valid_packages[i] - 1';
            // dp_update_range[i].second = first nr. (from left-to-right) (call it 'y') in the 'max_nr_valid_packages' array, s.t. y < 'max_nr_valid_packages[i] - 1'.
            const auto dp_update_range = equal_range(begin(max_nr_valid_packages), end(max_nr_valid_packages), max_nr_valid_packages[i] - 1, greater<int>());
            const int left_bound = max(int(dp_update_range.first - begin(max_nr_valid_packages)), right_valid[i] + 1);
            const int right_bound = dp_update_range.second - begin(max_nr_valid_packages) - 1;
                /* assert(left_bound <= right_bound); */
            suf_sum[i] = mod(suf_sum[i + 1] + (dp[i] = get_range_sum(left_bound, right_bound)));
        }

        cout << dp[0] << "\n";
    }
}
