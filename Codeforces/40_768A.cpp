#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, cnt = 0;
    vector<int> nrs;
    cin >> n;
    nrs.reserve(n);

    int nr;
    int lowest_elem = 1e9, highest_elem = 0;
    while (n--)
    {
        cin >> nr;
        lowest_elem = min(lowest_elem, nr);
        highest_elem = max(highest_elem, nr);
        nrs.emplace_back(nr);
    }

    for (int i = 0; i < nrs.size(); ++i)
    {
        if (nrs[i] > lowest_elem && nrs[i] < highest_elem)
        {
            ++cnt;
        }
    }
    
    cout << cnt;
}
