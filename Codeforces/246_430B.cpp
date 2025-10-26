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

    int n, k, x;
    cin >> n >> k >> x;

    vector<int> cols(n);
    for (int &col : cols)
    {
        cin >> col;
    }

    vector<int> to_insert;
    for (int i = 0; i < n; )
    {
        int nr_x_col = 0;
        for (; i < n && cols[i] != x; ++i)
            ;
        for (; i < n && cols[i] == x; ++i, ++nr_x_col)
            ;

        if (nr_x_col == 2)
        {
            to_insert.emplace_back(i);
        }
    }

    int res = 0;
    // O(n^3) (e.g., take a case where all colors are the same in the input).
    for (const int &pos : to_insert)
    {
        list<int> new_cols;
        new_cols.insert(end(new_cols), begin(cols), end(cols));
        auto it = begin(new_cols);
        advance(it, pos);
        new_cols.emplace(it, x);

        bool can_del;
        do
        {
            can_del = false;
            auto stop = end(new_cols);
            advance(stop, -2);

            for (auto it = begin(new_cols); it != stop; ++it)
            {
                auto it1 = it, it2 = it;
                advance(it1, 1), advance(it2, 2);
                if (*it == *it1 && *it1 == *it2)
                {
                    can_del = true;

                    for (int col = *it; it != end(new_cols) && *it == col; )
                    {
                        it = new_cols.erase(it);
                    }

                    break;
                }
            }
        } while (can_del);

        res = max(res, int(n - new_cols.size()));
    }

    cout << res;
}
