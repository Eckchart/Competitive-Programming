#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    string dir;
    cin >> n >> dir;
    vector<int> nrs;

    for (int i = 0, nr; i < n; ++i)
    {
        cin >> nr;

        nrs.emplace_back(nr);
    }

    bool ok = false;
    int res = 1e9;
    for (int i = 1; i < n; ++i)
    {
        if (dir[i] == 'L' && dir[i - 1] == 'R')
        {
            ok = true;
            res = min(res, (nrs[i] + nrs[i - 1]) / 2 - nrs[i - 1]);
        }
    }

    if (ok)
    {
        cout << res;
    }
    else
    {
        cout << -1;
    }
}
