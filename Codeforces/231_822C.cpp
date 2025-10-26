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
const int MAX_DUR = 2e5;
int n, x;


inline bool are_disjoint(const array<int, 3> &voucher1, const array<int, 3> &voucher2)
{
    return voucher1[1] < voucher2[0] || voucher2[1] < voucher1[0];
}


void b_search(const int i, int &cur_min_cost, const vector<array<int, 3>> &vouchers)
{
    int left = i + 1, right = n - 1, mid;
    const int dur1 = vouchers[i][1] - vouchers[i][0] + 1;
    while (left <= right)
    {
        mid = left + (right - left) / 2;
        const int dur2 = vouchers[mid][1] - vouchers[mid][0] + 1;

        if (dur1 + dur2 == x)
        {
            for (int go_left = mid;
                 go_left > i && vouchers[go_left][1] - vouchers[go_left][0] + 1 == dur2;
                 --go_left)
            {
                if (are_disjoint(vouchers[i], vouchers[go_left]))
                {
                    cur_min_cost = min(cur_min_cost, vouchers[i][2] + vouchers[go_left][2]);
                }
            }
            for (int go_right = mid + 1;
                 go_right < n && vouchers[go_right][1] - vouchers[go_right][0] + 1 == dur2;
                 ++go_right)
            {
                if (are_disjoint(vouchers[i], vouchers[go_right]))
                {
                    cur_min_cost = min(cur_min_cost, vouchers[i][2] + vouchers[go_right][2]);
                }
            }

            return;
        }

        if (dur1 + dur2 < x)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> x;

    vector<array<int, 3>> vouchers;
    bitset<MAX_DUR> exists_dur;
    for (int i = 0; i < n; ++i)
    {
        int beg, end, cost;
        cin >> beg >> end >> cost;

        vouchers.push_back({beg, end, cost});
        exists_dur[end - beg + 1] = true;
    }
    sort(begin(vouchers), end(vouchers), [](const array<int, 3> &voucher1, const array<int, 3> &voucher2)
    {
        return voucher1[1] - voucher1[0] < voucher2[1] - voucher2[0];
    });

    int i, biggest_dur = vouchers.back()[1] - vouchers.back()[0] + 1;
    for (i = 0; i < n && vouchers[i][1] - vouchers[i][0] + 1 < x - biggest_dur; ++i)
        ;
    int cur_min_cost = 2e9 + 1;
    for (; i < n && 2 * (vouchers[i][1] - vouchers[i][0] + 1) <= x; ++i)
    {
        if (!exists_dur[x - (vouchers[i][1] - vouchers[i][0] + 1)])
        {
            continue;
        }
        
        b_search(i, cur_min_cost, vouchers);
    }

    cout << (cur_min_cost == 2e9 + 1 ? -1 : cur_min_cost);
}
