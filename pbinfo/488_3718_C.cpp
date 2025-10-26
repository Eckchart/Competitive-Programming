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
const int MAX_SUM = 4e5;


int main()
{
    ifstream cin("tort.in");
    ofstream cout("tort.out");

    int N;
    cin >> N;
    vector<int> A(N);
    int tot_sum{};
    for (auto &nr : A)
    {
        cin >> nr;
        tot_sum += nr;
    }
    bitset<MAX_SUM> seen_suf_sum;
    for (int idx = N - 1, cur_suf_sum{}; ~idx; --idx)
    {
        seen_suf_sum[cur_suf_sum += A[idx]] = true;
    }
    int res{};
    for (int beg_suf_sum = 1; beg_suf_sum < tot_sum; ++beg_suf_sum)
    {
        for (int mult_suf_sum = beg_suf_sum; mult_suf_sum < tot_sum && seen_suf_sum[mult_suf_sum]; mult_suf_sum += beg_suf_sum, ++res)
            ;
    }

    cout << res;
}
