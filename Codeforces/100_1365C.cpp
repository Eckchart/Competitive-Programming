#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    vector<int> pos1(n + 1), left_dist(n), right_dist(n);
    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        pos1[nr] = i;
    }

    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;
        if (pos1[nr] > i)
        {
            ++right_dist[n - pos1[nr] + i];
        }
        else
        {
            ++right_dist[i - pos1[nr]];
        }
        if (i > pos1[nr])
        {
            ++left_dist[pos1[nr] + n - i];
        }
        else
        {
            ++left_dist[pos1[nr] - i];
        }
    }

    cout << max(*max_element(begin(left_dist), end(left_dist)), *max_element(begin(right_dist), end(right_dist)));
}


// Note: I think you can still do it with only one distance (instead of left-right),
// prolly by adjusting if it's otherwise negative and stuff; check editorial.