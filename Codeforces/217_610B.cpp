#include <iostream>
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
int n;


inline LL get_dist_to_next_min_litres(const int p, const int next_min_litres_pos)
{
    if (next_min_litres_pos >= p)
    {
        return next_min_litres_pos - p;
    }
    return n - p + next_min_litres_pos;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n;

    vector<int> litres(n + 1);
    LL min_litres = 1e9;
    for (int i = 1; i <= n; ++i)
    {
        cin >> litres[i];

        min_litres = min(min_litres, (LL)litres[i]);
    }

    deque<int> min_poss;  // min_positionS.
    int fmp = 0;  // first_min_pos.
    for (int i = 1; i <= n; ++i)
    {
        if (litres[i] == min_litres)
        {
            min_poss.emplace_back(i);
            if (fmp == 0)
            {
                fmp = i;
            }
        }
    }

    LL res_sqs = 0;
    for (int p = 1; p <= n; ++p)
    {
        if (min_poss.empty())
        {
            min_poss.emplace_back(fmp);
        }

        res_sqs = max(res_sqs, n * min_litres + get_dist_to_next_min_litres(p, min_poss.front()));

        if (p == min_poss.front())
        {
            min_poss.pop_front();
        }
    }

    cout << res_sqs;
}
