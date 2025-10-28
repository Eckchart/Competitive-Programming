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
// #define LOCAL


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int N, M;
    cin >> N >> M;
    vector<int> A(N);
    for (auto &nr : A)
    {
        cin >> nr;
    }
    vector<int> B(M);
    for (auto &nr : B)
    {
        cin >> nr;
    }
    sort(begin(A), end(A));
    sort(begin(B), end(B));

    int ans(1e9);
    for (const int nr : A)
    {
        const auto it = upper_bound(begin(B), end(B), nr);
        if (it == end(B))
        {
            ans = min(ans, nr - *prev(it));
        }
        else
        {
            // to the right, or same
            ans = min(ans, *it - nr);

            // to the left, or possibly same, too
            if (it != begin(B))
            {
                ans = min(ans, nr - *prev(it));
            }
        }
    }
    cout << ans;
}
