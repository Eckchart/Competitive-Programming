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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    ll k;
    cin >> n >> k;
    --k;

    vector<int> nrs(n);
    unordered_map<int, int> occ;
    occ.reserve(4 * n);
    occ.max_load_factor(0.25);
    for (int &nr : nrs)
    {
        cin >> nr;

        ++occ[nr];
    }
    sort(begin(nrs), end(nrs));

    cout << nrs[k / n] << " ";

    const int cnt = find(begin(nrs), end(nrs), nrs[k / n]) - begin(nrs);
    ll req_pos_in_nr = k - (ll)n * cnt;  // 'required_position_in_number'.
    for (const int nr : nrs)
    {
        if (occ[nrs[k / n]] > req_pos_in_nr)
        {
            cout << nr;

            return 0;
        }

        req_pos_in_nr -= occ[nrs[k / n]];
    }
}
