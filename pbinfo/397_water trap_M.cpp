#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    vector<short> nrs;
    vector<int> left_wall(n), right_wall(n);

    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        nrs.emplace_back(nr);

        if (i == 0)
        {
            left_wall[i] = i;
        }
        else
        {
            if (nr > nrs[left_wall[i - 1]])
            {
                left_wall[i] = i;
            }
            else
            {
                left_wall[i] = left_wall[i - 1];
            }
        }
    }

    for (int i = n - 1; ~i; --i)
    {
        if (i == n - 1)
        {
            right_wall[i] = i;
        }
        else
        {
            if (nrs[i] > nrs[right_wall[i + 1]])
            {
                right_wall[i] = i;
            }
            else
            {
                right_wall[i] = right_wall[i + 1];
            }
        }
    }

    int res = 0;
    for (int i = 0; i < n; ++i)
    {
        res += min(nrs[left_wall[i]], nrs[right_wall[i]]) - nrs[i];
    }

    cout << res;
}


// ID: #2084.