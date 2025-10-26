#include <iostream>
#include <vector>
#include <algorithm>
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

    // TWO POINTERS.
    int cur_beg = 0, cur_end = 0;
    int cur_min = nrs[0], cur_max = nrs[0];
    int res_max_len = 0;
    int min_pos = 0, max_pos = 0;
    while (true)
    {
        while (cur_max - cur_min <= 1)
        {
            ++cur_end;
            if (cur_end == n)
            {
                break;
            }
            if (nrs[cur_end] >= cur_max)
            {
                max_pos = cur_end;
            }
            else if (nrs[cur_end] <= cur_min)
            {
                min_pos = cur_end;
            }
            cur_max = max(cur_max, nrs[cur_end]);
            cur_min = min(cur_min, nrs[cur_end]);
        }

        // Current sequence *is* the interval [cur_beg, cur_end).
        res_max_len = max(res_max_len, cur_end - cur_beg);
        if (cur_end == n)
        {
            break;
        }
        
        cur_beg = min(min_pos, max_pos) + 1;
        
        if (max_pos == cur_end)
        {
            for (; cur_beg != cur_end && cur_max - nrs[cur_beg] > 1; ++cur_beg);
            cur_min = nrs[cur_beg];
            min_pos = cur_beg;
        }
        else  // min_pos = cur_end
        {
            for (; cur_beg != cur_end && nrs[cur_beg] - cur_min > 1; ++cur_beg);
            cur_max = nrs[cur_beg];
            max_pos = cur_beg;
        }
    }

    cout << res_max_len;
}
