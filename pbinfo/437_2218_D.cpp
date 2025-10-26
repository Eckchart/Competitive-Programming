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
    ifstream cin("set.in");
    ofstream cout("set.out");

    int N;
    cin >> N;

    set<int> nrs;
    while (N--)
    {
        int op;
        cin >> op;

        switch (op)
        {
        case 1:
        {
            int x;
            cin >> x;

            nrs.emplace(x);
            break;
        }
        case 2:
        {
            int x;
            cin >> x;

            auto pos = nrs.lower_bound(x);
            if (pos == end(nrs))
            {
                cout << "-1\n";
            }
            else
            {
                cout << *pos << "\n";
            }
            break;
        }
        default:
        {
            int x, y;
            cin >> x >> y;

            nrs.erase(nrs.lower_bound(x), nrs.upper_bound(y));
        }
        }
    }
}
