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
ifstream cin("mostenire.in");
ofstream cout("mostenire.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, K;
    cin >> N >> K;
    vector<int> nrs(N);
    for (auto &nr : nrs)
    {
        cin >> nr;
    }
    vector<int> pref(N);
    partial_sum(begin(nrs), end(nrs), begin(pref));

    // lb_sum - lower bound sum.
    auto get_segs = [&](const int lb_sum) -> pair<vector<pi>, int>
    {
        vector<pi> segs;
        int nr_segs{}, cur_sum{}, last_beg{};
        for (int i = 0; i < N; ++i)
        {
            if ((cur_sum += nrs[i]) >= lb_sum)
            {
                segs.push_back({last_beg, i});
                ++nr_segs;
                cur_sum = 0;
                last_beg = i + 1;
            }
        }
        if (segs.empty())
        {
            return {move(segs), 0};
        }
        if (last_beg ^ N)
        {
            segs.back().second = N - 1;
        }
        for ( ; nr_segs > K; --nr_segs)
        {
            const auto last_seg = segs.back();
            segs.pop_back();
            segs.back().second = last_seg.second;
        }
        return {move(segs), nr_segs};
    };

    int left = 1, right = 1e9, mid, res_lb_sum{};
    vector<pi> res_segs;
    while (left <= right)
    {
        mid = (left + right) / 2;
        auto cur_res = get_segs(mid);
        if (cur_res.second == K)
        {
            const auto min_it = min_element(begin(cur_res.first), end(cur_res.first), [&](const pi &e1, const pi &e2)
            {
                return pref[e1.second] - (e1.first ? pref[e1.first - 1] : 0) < pref[e2.second] - (e2.first ? pref[e2.first - 1] : 0);
            });
            const int cur_lb_sum = pref[min_it->second] - (min_it->first ? pref[min_it->first - 1] : 0);
            if (cur_lb_sum > res_lb_sum)
            {
                res_lb_sum = cur_lb_sum;
                res_segs.swap(cur_res.first);
            }
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    // Order the current 'res_segs' vector so as to obtain the actual resulting segments:
    unordered_map<int, vector<int>> order;
    sort(begin(res_segs), end(res_segs), [&](const pi &e1, const pi &e2)
    {
        return pref[e1.second] - (e1.first ? pref[e1.first - 1] : 0) > pref[e2.second] - (e2.first ? pref[e2.first - 1] : 0);
    });
    for (const auto &seg : res_segs)
    {
        static int son = 1;
        const int cur_sum = pref[seg.second] - (seg.first ? pref[seg.first - 1] : 0);
        order[cur_sum].emplace_back(son++);
    }
    sort(begin(res_segs), end(res_segs), [](const pi &e1, const pi &e2)
    {
        return e1.first < e2.first;
    });
    cout << res_lb_sum << "\n";
    for (const auto &seg : res_segs)
    {
        const int cur_sum = pref[seg.second] - (seg.first ? pref[seg.first - 1] : 0);
            /* assert(!order[cur_sum].empty()); */
        cout << order[cur_sum].back() << " " << seg.second - seg.first + 1 << "\n";
        order[cur_sum].pop_back();
    }
}


// ID: #2963.
