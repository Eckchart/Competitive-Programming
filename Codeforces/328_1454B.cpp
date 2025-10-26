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
const int MAX_N = 2e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        set<pii> nrs;
        int freq[MAX_N + 1]{};
        for (int i = 0; i < n; ++i)
        {
            int nr;
            cin >> nr;

            nrs.insert({nr, i + 1});
            ++freq[nr];
        }

        int res_idx{-1};
        for (const pii nr : nrs)
        {
            if (freq[nr.first] == 1)
            {
                res_idx = nr.second;
                break;
            }
        }

        cout << res_idx << "\n";
    }
}
