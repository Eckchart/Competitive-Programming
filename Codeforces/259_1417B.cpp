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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, T;
        cin >> n >> T;

        unordered_set<int> subopt_picks_for_group[2];
        for (int i = 0; i < 2; ++i)
        {
            subopt_picks_for_group[i].reserve(4 * n);
            subopt_picks_for_group[i].max_load_factor(0.25);
        }
        bool alternate = 0;  // It doesn't matter if we initialise this with 0 or 1.
        while (n--)
        {
            int nr;
            cin >> nr;

            if (subopt_picks_for_group[0].find(nr) == end(subopt_picks_for_group[0]))
            {
                cout << "0 ";

                if (T >= nr)
                {
                    subopt_picks_for_group[0].emplace(T - nr);
                }
            }
            else if (subopt_picks_for_group[1].find(nr) == end(subopt_picks_for_group[1]))
            {
                cout << "1 ";

                if (T >= nr)
                {
                    subopt_picks_for_group[1].emplace(T - nr);
                }
            }
            else
            {
                cout << (alternate ^= 1) << " ";
            }
        }

        cout << "\n";
    }
}
