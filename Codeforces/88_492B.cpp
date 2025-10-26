#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short n;
    int l;
    cin >> n >> l;

    vector<int> nrs;
    for (short i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        nrs.emplace_back(nr);
    }

    sort(begin(nrs), end(nrs));

    double max_dist = 0;
    for (short i = 1; i < n; ++i)
    {
        max_dist = max(max_dist, (nrs[i] - nrs[i - 1]) / 2.0);
    }

    // First conditions of these two ifs technically not necessary,
    // but the solution/program is way more intuitive like this.
    if (nrs[0] != 0 && nrs[0] > max_dist)
    {
        max_dist = nrs[0];
    }
    if (nrs[n - 1] != l && l - nrs[n - 1] > max_dist)
    {
        max_dist = l - nrs[n - 1];
    }

    cout << setprecision(9) << fixed << max_dist;
}