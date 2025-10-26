#include <iostream>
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
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> nrs(n), nr_existing(n + 1);
        for (int &nr : nrs)
        {
            cin >> nr;

            ++nr_existing[nr];
        }
        
        int max_nr_teams = 0;
        for (int s = 2 * n; s >= 2; --s)
        {
            int cur_nr_teams = 0;
            for (int nr = max(s - n, 1); nr <= s / 2; ++nr)
            {
                if (s == 2 * nr)
                {
                    cur_nr_teams += nr_existing[nr] / 2;
                }
                else
                {
                    cur_nr_teams += min(nr_existing[nr], nr_existing[s - nr]);
                }
            }
            max_nr_teams = max(max_nr_teams, cur_nr_teams);
        }

        cout << max_nr_teams << "\n";
    }
}
