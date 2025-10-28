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
ifstream cin("br.in");
ofstream cout("br.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, T;
    cin >> N >> T;
    vector<int> C(N);
    for (auto &cost : C)
    {
        cin >> cost;
    }
    vector<int> pref_C(N);
    partial_sum(begin(C), end(C), begin(pref_C));

    auto get_pref = [&](const int left, const int right) -> int
    {
        return pref_C[right] - (left ? pref_C[left - 1] : 0);
    };
    
    while (T--)
    {
        int k, x;
        cin >> k >> x;
        --k;
        const auto it = upper_bound(begin(pref_C) + k, end(pref_C), x + (k ? pref_C[k - 1] : 0));
        const int dr1 = it - begin(pref_C) - 1;
        int ans1 = dr1 - k + 1, ans2{};
        if (dr1 == N - 1)
        {
            const int new_x = x - get_pref(k, dr1);
            const auto it2 = upper_bound(begin(pref_C), begin(pref_C) + k, new_x);
            const int dr2 = it2 - begin(pref_C) - 1;
            ans2 = dr2 + 1;
        }
        cout << ans1 + ans2 << "\n";
    }
}
