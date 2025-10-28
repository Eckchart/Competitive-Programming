#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;
using pii = pair<int, int>;
vector<pair<int, pii>> adj;
vector<int> parent, tree_size;


inline void make_set(const int &vertex)
{
    parent[vertex] = vertex;
    tree_size[vertex] = 1;
}


int find_root(const int &vertex)
{
    if (parent[vertex] == vertex)
    {
        return vertex;
    }
    return parent[vertex] = find_root(parent[vertex]);
}


void unite_sets(int &node1, int &node2)
{
    node1 = find_root(node1);
    node2 = find_root(node2);
    if (node1 != node2)
    {
        if (tree_size[node2] > tree_size[node1])
        {
            swap(node1, node2);
        }
        parent[node2] = node1;
        tree_size[node1] += tree_size[node2];
    }
}


void Kruskal(const int &nr_nodes)
{
    for (int node = 1; node <= nr_nodes; ++node)
    {
        make_set(node);
    }

    sort(begin(adj), end(adj));

    int total_weight = 0;
    for (const auto &edge : adj)
    {
        int CC1 = find_root(edge.second.first), CC2 = find_root(edge.second.second);

        if (CC1 != CC2)
        {
            total_weight += edge.first;
            unite_sets(CC1, CC2);
        }
    }

    cout << total_weight;
}


int main()
{
    cin.sync_with_stdio(0);

    int T;
    cin >> T;

    while (T--)
    {
        int cur_max_vertex = 0;
        int nr_nodes, nr_edges;
        unordered_map<string, int> node_nr;
        cin >> nr_nodes >> nr_edges;
        parent.resize(nr_nodes + 1);
        tree_size.resize(nr_nodes + 1);

        while (nr_edges--)
        {
            string node1, node2;
            int weight;
            cin >> node1 >> node2 >> weight;
            
            if (node_nr[node1] == 0)
            {
                node_nr[node1] = ++cur_max_vertex;
            }
            if (node_nr[node2] == 0)
            {
                node_nr[node2] = ++cur_max_vertex;
            }

            adj.push_back({weight, {node_nr[node1], node_nr[node2]}});
            adj.push_back({weight, {node_nr[node2], node_nr[node1]}});
        }

        Kruskal(nr_nodes);
        if (T)
        {
            cout << "\n\n";
        }
        else
        {
            cout << "\n";
        }

        adj.clear();
    }
}
