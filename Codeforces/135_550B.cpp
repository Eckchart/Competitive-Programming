#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n, l, r, x;
    cin >> n >> l >> r >> x;

    vector<int> nrs;
    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        nrs.emplace_back(nr);
    }

    int res_ways = 0;
    // Iterate over all subsets:
    for (int i = 1; i < (1 << n); ++i)
    {
        int min_nr = 1e6, max_nr = 0, sum = 0;

        for (int t = 0; t < n; ++t)
        {
            if ((1 << t) & i)
            {
                min_nr = min(min_nr, nrs[t]);
                max_nr = max(max_nr, nrs[t]);
                sum += nrs[t];
            }
        }

        if (l <= sum && sum <= r && max_nr - min_nr >= x)
        {
            ++res_ways;
        }
    }

    cout << res_ways;
}