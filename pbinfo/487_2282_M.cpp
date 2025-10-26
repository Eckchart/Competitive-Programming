#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
vector<int> parent, tree_depth;


inline int find_leader(const int node)
{
    if (parent[node] == node)
    {
        return node;
    }
    return parent[node] = find_leader(parent[node]);
}


void merge(int node1, int node2)
{
    if (tree_depth[node1] < tree_depth[node2])
    {
        swap(node1, node2);
    }
    tree_depth[node1] += tree_depth[node1] == tree_depth[node2];
    parent[node2] = node1;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    parent.resize(n + 1), tree_depth.resize(n + 1);
    iota(begin(parent), end(parent), 0);
    vector<pi> queries(m);
    for (auto &query : queries)
    {
        cin >> query.first >> query.second;
    }

    int cur_nr_CCs = n;
    for (int i = m - 1; ~i; --i)
    {
        const int node1 = find_leader(queries[i].first), node2 = find_leader(queries[i].second);

        queries[i].first = cur_nr_CCs;  // No additional vector requiring O(n) space this way ;d
        if (node1 != node2)
        {
            --cur_nr_CCs;
            merge(node1, node2);
        }
    }

    for (const auto &ans : queries)
    {
        cout << ans.first << "\n";
    }
}
