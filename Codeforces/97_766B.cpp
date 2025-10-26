#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    vector<int> nrs;

    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        nrs.emplace_back(nr);
    }

    sort(begin(nrs), end(nrs));

    for (int i = 0; i < n - 2; ++i)
    {
        if (nrs[i] + nrs[i + 1] > nrs[i + 2])
        {
            cout << "YES";
            return 0;
        }
    }

    cout << "NO";
}