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
const int MAX_NR = 2e5;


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

        vector<int> nrs(n);
        for (int &nr : nrs)
        {
            cin >> nr;
        }

        nrs.erase(unique(begin(nrs), end(nrs)), end(nrs));
        const int new_nr_nrs = nrs.size();
        if (new_nr_nrs == 1)
        {
            cout << "0\n";
            continue;
        }

        int freq[MAX_NR + 1]{};
        for (int i = 1; i < new_nr_nrs - 1; ++i)
        {
            ++freq[nrs[i]];
        }

        int res = MAX_NR;
        for (const int nr : nrs)
        {
            res = min(res, freq[nr]);
        }
        cout << res + 1 << "\n";
    }
}
