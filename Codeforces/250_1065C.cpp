#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_HEIGHT = 2e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, k;
    cin >> n >> k;

    vector<int> heights(n);
    LL total_height = 0;
    vector<int> decr_heights;
    for (int &height : heights)
    {
        cin >> height;

        total_height += height;
        decr_heights.emplace_back(height);
    }
    sort(begin(decr_heights), end(decr_heights), greater<int>());
    const int max_height = decr_heights.front(), min_height = decr_heights.back();

    vector<LL> nr_above(MAX_HEIGHT, total_height);
    for (int H = 1, cur_rem = n; !decr_heights.empty(); ++H)
    {
        nr_above[H] = total_height -= cur_rem;

        while (!decr_heights.empty() && H == decr_heights.back())
        {
            decr_heights.pop_back();
            --cur_rem;
        }
    }

    LL nr_del = 0;
    int upper_height = max_height - 1, nr_good_slices;
    for (nr_good_slices = 0; nr_del < nr_above[min_height]; ++nr_good_slices)
    {
        int left = 0, right = upper_height, mid;
        int chosen_height;
        while (left <= right)
        {
            mid = (left + right) / 2;

            if (nr_above[mid] - nr_del <= k)
            {
                chosen_height = mid;
                right = mid - 1;  // Greedily try to remove more cubes.
            }
            else
            {
                left = mid + 1;
            }
        }
        
        upper_height = chosen_height - 1;
        nr_del = nr_above[chosen_height];
    }

    cout << nr_good_slices;
}


// Note: Yes, you can choose the height H = 0, of course given that the number of cubes above
// that height is <= k.
