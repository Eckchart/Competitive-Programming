#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> nrs(n);
    
    for (int i = 0; i < n; ++i)
    {
        cin >> nrs[i];
    }

    cout << nrs[1] - nrs[0] << " " << nrs[n - 1] - nrs[0] << "\n";
    for (int i = 1; i < n - 1; ++i)
    {
        cout << min(nrs[i] - nrs[i - 1], nrs[i + 1] - nrs[i]) << " ";
        cout << max(nrs[i] - nrs[0], nrs[n - 1] - nrs[i]) << "\n";
    }
    cout << nrs[n - 1] - nrs[n - 2] << " " << nrs[n - 1] - nrs[0];
}
