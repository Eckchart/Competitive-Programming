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
vector<int> tree_size, parent;


struct Edge
{
    int weight;
    pii edge;
    int key;

    inline bool operator<(const Edge &other)
    {
        return this->weight < other.weight;
    }
};


inline void make_set(const int node)
{
    parent[node] = node;
    tree_size[node] = 1;
}


int find_leader(const int node)
{
    if (parent[node] == node)
    {
        return node;
    }
    return parent[node] = find_leader(parent[node]);
}


void unite_sets(int node1, int node2)
{
    node1 = find_leader(node1);
    node2 = find_leader(node2);

    if (node1 != node2)
    {
        if (tree_size[node1] < tree_size[node2])
        {
            swap(node1, node2);
        }
        parent[node2] = node1;
        tree_size[node1] += tree_size[node2];
    }
}


int Kruskal(const int n, vector<Edge> &adj)
{
    for (int node = 1; node <= n; ++node)
    {
        make_set(node);
    }
    sort(begin(adj), end(adj));

    int min_cost_MST_val = 0;
    vector<int> res_min_MST_edges;
    for (const Edge &cur_edge : adj)
    {
        int node1 = cur_edge.edge.first, node2 = cur_edge.edge.second;

        if (find_leader(node1) != find_leader(node2))
        {
            res_min_MST_edges.emplace_back(cur_edge.key);
            min_cost_MST_val += cur_edge.weight;
            unite_sets(node1, node2);
        }
    }

    int sec_best_MST_val = 0x3f3f3f3f;
    for (const int key_of_excluded_edge : res_min_MST_edges)
    {
        for (int node = 1; node <= n; ++node)
        {
            make_set(node);
        }

        int cur_sec_best_MST_val = 0, nr_edges_of_sec_best_MST = 0;
        for (const Edge &cur_edge : adj)
        {
            if (cur_edge.key == key_of_excluded_edge)
            {
                continue;
            }
            
            int node1 = cur_edge.edge.first, node2 = cur_edge.edge.second;
            if (find_leader(node1) != find_leader(node2))
            {
                ++nr_edges_of_sec_best_MST;
                cur_sec_best_MST_val += cur_edge.weight;
                unite_sets(node1, node2);
            }
        }

        if (nr_edges_of_sec_best_MST == n - 1)
        {
            sec_best_MST_val = min(sec_best_MST_val, cur_sec_best_MST_val);
        }
    }

    return sec_best_MST_val;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    for (int CASE_NR = 1; CASE_NR <= t; ++CASE_NR)
    {
        int nr_nodes, nr_edges;
        cin >> nr_nodes >> nr_edges;
        tree_size.resize(nr_nodes + 1), parent.resize(nr_nodes + 1);
        
        vector<Edge> adj;
        for (int node = 1; node <= nr_nodes; ++node)
        {
            make_set(node);
        }
        for (int i = 0; i < nr_edges; ++i)
        {
            int x, y, weight;
            cin >> x >> y >> weight;

            adj.push_back({weight, {x, y}, i});
            adj.push_back({weight, {y, x}, i});
            unite_sets(x, y);
        }

        // Check if a *BEST MST* is possible at all (i.e. check if the initial given graph is connected).
        bool best_MST_possible = true;
        for (int node1 = 1; node1 < nr_nodes && best_MST_possible; ++node1)
        {
            for (int node2 = node1 + 1; node2 <= nr_nodes; ++node2)
            {
                if (find_leader(node1) != find_leader(node2))
                {
                    best_MST_possible = false;
                    break;
                }
            }
        }
        if (!best_MST_possible)
        {
            cout << "Case #" << CASE_NR << " : No way\n";
            continue;
        }

        if (nr_edges == nr_nodes - 1)
        {
            cout << "Case #" << CASE_NR << " : No second way\n";
            continue;
        }

        cout << "Case #" << CASE_NR << " : " << Kruskal(nr_nodes, adj) << "\n";
    }
}
