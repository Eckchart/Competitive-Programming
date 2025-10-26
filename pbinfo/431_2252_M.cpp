#include <fstream>
#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <random>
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
#include <tuple>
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
using pld = pair<LD, LD>;
const LL MAX_X = 1e6 * 5e5;


bool is_valid(const LL x, const int k, const vector<int> &nrs)
{
    int nr_transports = 1;
    LL cur_sum = 0;
    for (const int &nr : nrs)
    {
        if (nr > x)
        {
            return false;
        }
        
        if (cur_sum + nr <= x)
        {
            cur_sum += nr;
        }
        else
        {
            ++nr_transports;
            cur_sum = nr;
        }
    }

    return nr_transports <= k;
}


LL b_search(const int k, const vector<int> &nrs)
{
    LL left = 1, right = MAX_X, mid;
    while (left <= right)
    {
        mid = (left + right) / 2;

        if (is_valid(mid, k, nrs))
        {
            right = mid - 1;
        }
        else
        {
            left = mid + 1;
        }
    }

    return left;
}


int main()
{
    ifstream cin("profu.in");
    ofstream cout("profu.out");

    LL n, k;
    cin >> n >> k;

    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    cout << b_search(k, nrs);
}
