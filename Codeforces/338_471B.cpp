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
const int MAX_NR = 2e3;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector<pii> nrs(n);
    int occ[MAX_NR + 1]{};
    for (int i = 0; i < n; ++i)
    {
        cin >> nrs[i].first;
        nrs[i].second = i + 1;

        ++occ[nrs[i].first];
    }
    sort(begin(nrs), end(nrs));
    sort(begin(occ), end(occ), greater<int>());

    if (occ[0] >= 3 || (occ[0] >= 2 && occ[1] >= 2))
    {
        cout << "YES\n";

        for (const pii &nr : nrs)
        {
            cout << nr.second << " ";
        }
        cout << "\n";
        for (int i = 0; i < n - 1; ++i)
        {
            if (nrs[i].first == nrs[i + 1].first)
            {
                swap(nrs[i], nrs[i + 1]);
            }
            cout << nrs[i].second << " ";
        }
        cout << nrs[n - 1].second << "\n";
        bool done_swap{false};
        for (int i = 0; i < n - 1; ++i)
        {
            if (!done_swap && nrs[i].first == nrs[i + 1].first)
            {
                done_swap = true;
                swap(nrs[i], nrs[i + 1]);
            }
            cout << nrs[i].second << " ";
        }
        cout << nrs[n - 1].second;
    }
    else
    {
        cout << "NO";
    }
}
