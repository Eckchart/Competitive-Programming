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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_NR = 1e4;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, a, x, y;
    cin >> n >> a >> x >> y;

    queue<int> cur_nrs;
    set<int> res_nrs;
    bitset<MAX_NR + 1> was_added;
    if (a <= n)
    {
        was_added[a] = 1;
        cur_nrs.emplace(a);
    }
    while (!cur_nrs.empty())
    {
        int cur_elem = cur_nrs.front();
        res_nrs.emplace(cur_elem);
        cur_nrs.pop();
        
        if (cur_elem + x <= n && !was_added[cur_elem + x])
        {
            was_added[cur_elem + x] = 1;
            cur_nrs.emplace(cur_elem + x);
        }
        if (cur_elem + y <= n && !was_added[cur_elem + y])
        {
            was_added[cur_elem + y] = 1;
            cur_nrs.emplace(cur_elem + y);
        }
    }

    for (const int &nr : res_nrs)
    {
        cout << nr << " ";
    }
}
