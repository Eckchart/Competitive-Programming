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

    unordered_set<int> nodes;
    nodes.reserve(4 * 2 * 1e6);
    nodes.max_load_factor(0.25);
    int x, y, nr_edges;
    for (nr_edges = 0; cin >> x >> y; ++nr_edges)
    {
        cerr << x << ", " << y << endl;
        nodes.emplace(x), nodes.emplace(y);
    }

    cout << 2 + nr_edges - nodes.size();  // Euler's Formula: V - E + F = 2 => F = 2 + E - V.
}
