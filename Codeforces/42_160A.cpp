#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> nrs;
    nrs.reserve(n);

    int nr, tot_sum = 0;
    while (n--)
    {
        cin >> nr;
        tot_sum += nr;
        nrs.emplace_back(nr);
    }
    sort(begin(nrs), end(nrs), greater<int>());

    int my_sum = 0, cnt = 0;
    for (int i = 0; i < nrs.size(); ++i)
    {
        if (my_sum <= tot_sum - my_sum)
        {
            ++cnt;
            my_sum += nrs[i];
        }
        else
        {
            break;
        }
    }

    cout << cnt;
}