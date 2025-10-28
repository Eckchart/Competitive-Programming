#include <bits/stdc++.h>
#include <cassert>
using namespace std;
typedef pair<int, int> pi;
vector<int> parent, tree_depth;


int find_root(const int vertex)
{
    if (parent[vertex] == vertex)
    {
        return vertex;
    }
    return parent[vertex] = find_root(parent[vertex]);
}


void merge(int node1, int node2)
{
    if (tree_depth[node2] > tree_depth[node1])
    {
        swap(node1, node2);
    }
    parent[node2] = node1;
    tree_depth[node1] += tree_depth[node1] == tree_depth[node2];
}


int main()
{
    ifstream cin("channels.in");
    ofstream cout("channels.out");

    int n, m;
    cin >> n >> m;

    parent.resize(n + 1), tree_depth.resize(n + 1);
    iota(begin(parent), end(parent), 0);
    vector<pair<pi, int>> edges;
    while (m--)
    {
        int i, j, w;
        cin >> i >> j >> w;

        edges.push_back({{i, j}, w});
        edges.push_back({{j, i}, w});
    }

    int k;
    cin >> k;

    int cur_nr_CCs = n;
    for (const auto &edge : edges)
    {
        if (edge.second >= k)
        {
            const int leader1 = find_root(edge.first.first);
            const int leader2 = find_root(edge.first.second);
            if (leader1 != leader2)
            {
                merge(leader1, leader2);
                --cur_nr_CCs;
            }
        }
    }

    cout << cur_nr_CCs - 1;
}
