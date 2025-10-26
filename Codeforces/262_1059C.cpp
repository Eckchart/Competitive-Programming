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

    int n;
    cin >> n;

    int cur_biggest_nr = n, cur_pow2 = 2, nr_nrs = n;
    while (cur_biggest_nr / cur_pow2)
    {
        for (int i = 0; i < nr_nrs - cur_biggest_nr / cur_pow2; ++i)
        {
            cout << cur_pow2 / 2 << " ";
        }

        nr_nrs = cur_biggest_nr / cur_pow2;
        cur_biggest_nr -= cur_biggest_nr % cur_pow2;
        cur_pow2 *= 2;
    }

    const int alt = cur_biggest_nr + cur_pow2 / 4;
    cout << (alt <= n ? alt : cur_biggest_nr);
}
