#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR_NODES = 1e5;
int n;
bitset<MAX_NR_NODES + 1> was_visited;


void dfs(const int vertex, const int K, const vector<vector<pii>> &adj, const int end_vertex = n)
{
    was_visited[vertex] = 1;
    if (vertex == end_vertex)
    {
        return;
    }

    for (const pii &adj_node : adj[vertex])
    {
        if (was_visited[end_vertex])
        {
            return;
        }

        if (!was_visited[adj_node.second] && K >= adj_node.first)
        {
            dfs(adj_node.second, K, adj);
        }
    }
}


int main()
{
    ifstream cin("Ohoo.in");
    ofstream cout("Ohoo.out");

    int m;
    cin >> n >> m;

    vector<vector<pii>> adj(n + 1);
    while (m--)
    {
        int x, y, r;
        cin >> x >> y >> r;

        adj[x].push_back({r, y});
        adj[y].push_back({r, x});
    }

    int left = 1, right = 1e6, mid;
    while (left <= right)
    {
        mid = (left + right) / 2;

        dfs(1, mid, adj);

        if (was_visited[n])
        {
            right = mid - 1;
        }
        else
        {
            left = mid + 1;
        }
        was_visited.reset();
    }

    cout << left;
}


// DSU solution for this problem is below:

/*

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
vector<int> parent, tree_depth;


void make_set(const int nr_nodes)
{
    parent.resize(nr_nodes + 1), tree_depth.resize(nr_nodes + 1);
    iota(begin(parent), end(parent), 0);
}


int find_root(const int node)
{
    if (parent[node] == node)
    {
        return node;
    }
    return parent[node] = find_root(parent[node]);
}


void merge(int node1, int node2)
{
    node1 = find_root(node1), node2 = find_root(node2);

    if (node1 != node2)
    {
        if (tree_depth[node1] < tree_depth[node2])
        {
            swap(node1, node2);
        }

        parent[node2] = node1;
        tree_depth[node1] += tree_depth[node1] == tree_depth[node2];
    }
}


int solve(const int n, vector<pair<int, pii>> &adj)
{
    sort(begin(adj), end(adj));

    int res_min_pow;
    for (const auto &edge : adj)
    {
        res_min_pow = edge.first;
        const int node1 = edge.second.first, node2 = edge.second.second;

        merge(node1, node2);
        if (find_root(1) == find_root(n))
        {
            break;
        }
    }

    return res_min_pow;
}


int main()
{
    ifstream cin("Ohoo.in");
    ofstream cout("Ohoo.out");

    int n, m;
    cin >> n >> m;

    make_set(n);
    vector<pair<int, pii>> adj;
    while (m--)
    {
        int x, y, r;
        cin >> x >> y >> r;

        // Because of how DSU works, we actually can just leave either of these (instead of having both),
        // and e.g. it'll still be correct for a test like:
        // 4 2
        // 1 2 1
        // 4 2 3
        // (if you only leave 'adj.push_back({r, {x, y}})', say)
        adj.push_back({r, {x, y}});
        adj.push_back({r, {y, x}});
    }

    cout << solve(n, adj);
}

*/
