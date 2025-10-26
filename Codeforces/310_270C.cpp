#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
int n, pow4[15];
vector<pii> nrs;


bool is_valid(const int p)
{
    for (const pii &nr : nrs)
    {
        if (p - nr.first <= 0 || (p - nr.first <= 14 && pow4[p - nr.first] < nr.second))
        {
            return false;
        }
    }
    return true;
}


int bin_search()
{
    int left = 0, right = 1e9 + 15, mid;
    while (left <= right)
    {
        mid = left + (right - left) / 2;

        if (is_valid(mid))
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


void precalc()
{
    for (int i = 0, cur_pow4 = 1; i < 15; ++i, cur_pow4 *= 4)
    {
        pow4[i] = cur_pow4;
    }
}


int main()
{
    precalc();
    
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n;

    nrs.resize(n);
    for (pii &nr : nrs)
    {
        cin >> nr.first >> nr.second;
    }

    cout << bin_search();
}
