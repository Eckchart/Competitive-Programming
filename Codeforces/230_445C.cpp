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
const int MAX_NODES = 500;
vector<int> node_vals(MAX_NODES + 1);


inline bool comp(const array<int, 3> &edge1, const array<int, 3> &edge2)
{
    int num1 = node_vals[edge1[0]] + node_vals[edge1[1]],
        num2 = node_vals[edge2[0]] + node_vals[edge2[1]];

    return num1 * edge2[2] > num2 * edge1[2];
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout.precision(9);
    cout.flags(ios::fixed);

    int n, m;
    cin >> n >> m;

    for (int node = 1; node <= n; ++node)
    {
        cin >> node_vals[node];
    }

    vector<array<int, 3>> edge_vals;
    while (m--)
    {
        int node1, node2, val;
        cin >> node1 >> node2 >> val;

        edge_vals.push_back({node1, node2, val});
    }

    if (edge_vals.empty())
    {
        cout << 0.0;
    }
    else
    {
        sort(begin(edge_vals), end(edge_vals), comp);

        int node1 = edge_vals.front()[0], node2 = edge_vals.front()[1];
        cout << (LD)(node_vals[node1] + node_vals[node2]) / edge_vals.front()[2];
    }
}
