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
ifstream cin("dicsi.in");
ofstream cout("dicsi.out");
const int MAX_N = 1e5;


int main()
{
    int N;
    ::cin >> N;

    array<int, MAX_N + 1> children_cols{};
    children_cols[1] = 1;
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 2 * i; j <= N; j += i)
        {
            children_cols[j] = max(children_cols[j], children_cols[i] + 1);
        }
    }

    unordered_set<int> seen_cols;
    seen_cols.reserve(4 * N), seen_cols.max_load_factor(0.25);
    int nr_diff_cols{};
    for (int i = 1; i <= N; ++i)
    {
        nr_diff_cols += seen_cols.emplace(children_cols[i]).second;
    }
    ::cout << nr_diff_cols << "\n";
    /* Or, you can also just do:
     * ::cout << log2(N) + 1 << "\n";
     */
    for (int i = 1; i <= N; ++i)
    {
        ::cout << children_cols[i] << " ";
    }
}
