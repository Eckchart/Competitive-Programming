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
    ifstream cin("secvente.in");
    ofstream cout("secvente.out");

    int n, t;
    string S;
    cin >> n >> t >> S;

    vector<int> pref_nr_ones(n, S.front() == '1');
    for (int i = 1; i < n; ++i)
    {
        pref_nr_ones[i] = pref_nr_ones[i - 1] + (S[i] == '1');
    }
    if (pref_nr_ones[n - 1] < 2 * t)
    {
        cout << "-1";
        return 0;
    }

    auto get_nr_ones_in_range = [&](const int a, const int b) -> int
    {
        return pref_nr_ones[b] - (a ? pref_nr_ones[a - 1] : 0);
    };

    // max_suf_nr_ones[i] = maximum number of 1's in a contiguous substring of length *EXACTLY* 't',
    // considering only contiguous substrings in the range [i, n - 1] (i.e. their entirety is in that range,
    // no part/element of it surpassing the range!).
    vector<int> max_suf_nr_ones(n - t + 1);
    max_suf_nr_ones[n - t] = get_nr_ones_in_range(n - t, n - 1);
    for (int i = n - 1 - t; i >= t; --i)
    {
        max_suf_nr_ones[i] = max(max_suf_nr_ones[i + 1], get_nr_ones_in_range(i, i + t - 1));
    }

    int res = 2e9;
    for (int i = 0; i + t - 1 < n - t; ++i)
    {
        res = min(res, 2 * t - get_nr_ones_in_range(i, i + t - 1) - max_suf_nr_ones[i + t]);
    }

    cout << res;
}
