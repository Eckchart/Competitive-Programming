#include <iostream>
#include <algorithm>
using namespace std;
const int MAX_X = 1e4 - 1;
int max_height[MAX_X + 1];


int main()
{
    cin.sync_with_stdio(0);

    int beg, height, end;
    int min_beg = 1e4, max_end = 0;
    while (cin >> beg >> height >> end)
    {
        // '< end' and not '<= end' because, when a building "ends", we have 2 possibilities:
        // 1. There is no other building at the point where the current building ends, in which case
        // we output the end of the current building (i.e. the current x-coordinate) and 0.
        // 2. There is (at least) a building at the point where the current building ends, in
        // which case we output the end of the current building (i.e., again, the current
        // x-coordinate) and the (maximum) height of all the existing buildings at the end of
        // the current building.
        // However, it's not hard to see that for both cases we always output the current x-coordinate,
        // and then simply the maxmimum height of any building for which the current x-coordinate is
        // >= than *their* beginning x-coordinate and < than *their* ending x-coordinate ('<' and not
        // '<=' because if we have 2 buildings ending at the same x-coordinate, then that simply doesn't
        // affect anything we've said).
        // So we don't actually need to treat those cases separately, but by breaking down the problem
        // like that, I guess it helps to understand that doing '<=' instead of '<' is unnecessary and
        // wrong most of the time as well (which, for what we're doing, means it's simply not correct).
        for (int i = beg; i < end; ++i)
        {
            max_height[i] = max(max_height[i], height);
        }
        min_beg = min(min_beg, beg);
        max_end = max(max_end, end);
    }

    // Beginning with 0 (sentinel value), and not some value like max_height[min_beg]
    // so that we also output the x-coordinate and the height of the first building,
    // all in the for block.
    int height_so_far = 0;
    for (int x = min_beg; x <= max_end; ++x)
    {
        // If we have a change in height.
        if (height_so_far != max_height[x])
        {
            if (x != max_end)
            {
                cout << x << " " << max_height[x] << " ";
            }
            else
            {
                cout << x << " " << max_height[x] << "\n";
            }
            height_so_far = max_height[x];
        }
    }
}


// Also see https://algorithmist.com/wiki/UVa_105.
