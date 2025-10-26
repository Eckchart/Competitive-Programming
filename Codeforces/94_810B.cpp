#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;
using LL = long long;
priority_queue<int, vector<int>, greater<int>> added_sum;


int main()
{
    cin.sync_with_stdio(0);

    int n, f, heap_size = 0;
    cin >> n >> f;

    LL init_sum = 0;
    for (int i = 0; i < n; ++i)
    {
        int k, l;
        cin >> k >> l;

        init_sum += min(k, l);

        if (l <= k || f == 0)
        {
            continue;
        }
        
        if (2 * k <= l)
        {
            if (heap_size != f)
            {
                added_sum.emplace(k);
                ++heap_size;
            }
            else if (k > added_sum.top())
            {
                added_sum.pop();
                added_sum.emplace(k);
            }
        }
        else
        {
            if (heap_size != f)
            {
                added_sum.emplace(l - k);
                ++heap_size;
            }
            else if (l - k > added_sum.top())
            {
                added_sum.pop();
                added_sum.emplace(l - k);
            }
        }
    }

    while (!added_sum.empty())
    {
        init_sum += added_sum.top();
        added_sum.pop();
    }

    cout << init_sum;
}


// Might be interesting to read editorial code, which is based on sorting
// in a particular way, and 1/2 simple observations.
