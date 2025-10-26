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
vector<int> nrs, tmp;


void Merge_Sort(const int left, const int right)
{
    if (left == right)
    {
        return;
    }

    const int mid = (left + right) >> 1;
    Merge_Sort(left, mid);
    Merge_Sort(mid + 1, right);
    int i = left, j = mid + 1;
    while (i <= mid && j <= right)
    {
        tmp.emplace_back(nrs[i] < nrs[j] ? nrs[i++] : nrs[j++]);
    }
    while (i <= mid)
    {
        tmp.emplace_back(nrs[i++]);
    }
    while (j <= right)
    {
        tmp.emplace_back(nrs[j++]);
    }
    for (int k = right; k >= left; --k, tmp.pop_back())
    {
        nrs[k] = tmp.back();
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;

    tmp.reserve(n), nrs.resize(n);
    for (auto &nr : nrs)
    {
        cin >> nr;
    }

    Merge_Sort(0, n - 1);
    for (const int nr : nrs)
    {
        cout << nr << " ";
    }
}
