#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int b_search(const int &cur_ind, const int &n, const int &d, const vector<int> &nrs)
{
    int left = cur_ind + 1, right = n - 1, mid;
    while (left <= right)
    {
        mid = left + (right - left) / 2;

        if (nrs[mid] - nrs[cur_ind] <= d)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return right - cur_ind;
}


int main()
{
    cin.sync_with_stdio(0);

    int n, d;
    cin >> n >> d;

    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    LL res = 0;
    for (int i = 0; i < n; ++i)
    {
        int good_range = b_search(i, n, d, nrs);

        res += ((LL)good_range * (good_range - 1)) / 2;
    }

    cout << res;
}
