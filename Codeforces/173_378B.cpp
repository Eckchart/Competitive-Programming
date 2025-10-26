#include <iostream>
#include <numeric>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


inline int op(const int &lhs, const pair<int, bool> &rhs)
{
    return lhs + rhs.second;
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    vector<pair<int, bool>> nrs;
    for (int i = 0; i < n; ++i)
    {
        int nr1, nr2;
        cin >> nr1 >> nr2;

        nrs.push_back({nr1, 0});
        nrs.push_back({nr2, 1});
    }

    sort(begin(nrs), end(nrs));
    int pref_sum = accumulate(begin(nrs), begin(nrs) + n, 0, op);

    int up_bound1 = max(n / 2, n - pref_sum);
    int up_bound2 = max(n / 2, pref_sum);

    for (int i = 0; i < n; ++i)
    {
        cout << (i < up_bound1 ? "1" : "0");
    }
    cout << "\n";
    for (int i = 0; i < n; ++i)
    {
        cout << (i < up_bound2 ? "1" : "0");
    }
}