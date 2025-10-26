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


int main()
{
    ifstream cin("tri.in");
    ofstream cout("tri.out");

    int n;
    cin >> n;

    int nr_odd_nrs{};
    vector<int> odd_nrs_idxs;
    vector<ll> nrs(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> nrs[i];

        if (nrs[i] & 1)
        {
            odd_nrs_idxs.emplace_back(i);
            ++nr_odd_nrs;
        }
    }

    vector<ll> pref(n);
    partial_sum(begin(nrs), end(nrs), begin(pref));

    auto get_imbalance = [](const ll left_sum, const ll right_sum) -> ll
    {
        return llabs(left_sum - right_sum);
    };

    pair<ll, pi> res = {1e18, {0, 0}};
    for (int i = nr_odd_nrs - 1; i - 2 >= 0; --i)
    {
        const int left_idx = odd_nrs_idxs[i - 2], bet_idx = odd_nrs_idxs[i - 1], right_idx = odd_nrs_idxs[i];

        const ll cur_imbalance = get_imbalance(pref[bet_idx - 1] - pref[left_idx], pref[right_idx - 1] - pref[bet_idx]);
        if (cur_imbalance < res.first)
        {
            res = {cur_imbalance, {left_idx + 1, right_idx + 1}};
        }
    }

    cout << res.second.first << " " << res.second.second;
}
