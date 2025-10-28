#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using pii = pair<int, int>;
int T, N, M;
vector<int> parent, tree_size;


struct Edge
{
    // Weight of the edge.
    int weight;

    // The edge itself, having endpoints at 'edge.first' and 'edge.second' (or vice-versa,
    // since we're dealing with an undirected graph).
    pii edge;

    // A key (which could also be compared to some kind of index) given to every edge, such that
    // we may *UNIQUELY* identify *EVERY* given edge, no matter if it connects the same vertices,
    // or it if connects the same vertices and *ALSO* has the same weight as another edge which also
    // connects those two same vertices (i.e. if we have >= 2 edges with the same weight connecting
    // the same vertices).
    int key;

    inline bool operator<(const Edge &other)
    {
        return weight < other.weight;
    }
};
vector<Edge> adj;


inline void make_set(const int &vertex)
{
    parent[vertex] = vertex;
    tree_size[vertex] = 1;
}


int find_leader(const int &vertex)
{
    if (vertex == parent[vertex])
    {
        return vertex;
    }
    return parent[vertex] = find_leader(parent[vertex]);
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


void Kruskal(const int N)
{
    for (int school = 1; school <= N; ++school)
    {
        make_set(school);
    }

    sort(begin(adj), end(adj));

    int best_total_weight = 0;
    vector<int> res_edges;
    for (const auto &cur_edge : adj)
    {
        int CC1 = cur_edge.edge.first, CC2 = cur_edge.edge.second;

        if (find_leader(CC1) != find_leader(CC2))
        {
            res_edges.emplace_back(cur_edge.key);
            best_total_weight += cur_edge.weight;
            unite_sets(CC1, CC2);
        }
    }

    cout << best_total_weight << " ";

    // BEST MST FOUND;
    // GETTING SECOND BEST MST NOW:

    int res_sec_best_total_weight = 0x3F3F3F3F;

    for (const auto &excluded_edge : res_edges)
    {
        for (int school = 1; school <= N; ++school)
        {
            make_set(school);
        }

        int cur_sec_best_total_weight = 0, cur_nr_edges = 0;

        for (const auto &cur_edge : adj)
        {
            int CC1 = cur_edge.edge.first, CC2 = cur_edge.edge.second;

            // Second condition checks if two edges are the same (returns *false* if they are, else true).
            // This helps us in obtaining the second best MST, wherein we exclude an edge from the MST,
            // and try to build a new MST (from zero, i.e. just like if we wanted to build/obtain the MST,
            // the *ONLY* difference this time being that we're doing that without including the edge 'excluded_edge'
            // in the resulting spanning tree) completely without that edge, and so we must also always check
            // before uniting two connected components if the newly made edge isn't the one we excluded.
            if (find_leader(CC1) != find_leader(CC2) && cur_edge.key != excluded_edge)
            {
                cur_sec_best_total_weight += cur_edge.weight;
                ++cur_nr_edges;
                unite_sets(CC1, CC2);
            }
        }

        // We do actually have to check if we can connect *ALL* the
        // nodes without the current excluded edge.
        if (cur_nr_edges == N - 1)
        {
            res_sec_best_total_weight = min(res_sec_best_total_weight, cur_sec_best_total_weight);
        }
    }

    cout << res_sec_best_total_weight << "\n";
}


int main()
{
    cin.sync_with_stdio(0);

    cin >> T;

    while (T--)
    {
        cin >> N >> M;
        parent.resize(N + 1);
        tree_size.resize(N + 1);

        while (M--)
        {
            int i, j, weight;
            cin >> i >> j >> weight;

            adj.push_back({weight, {i, j}, M});
            adj.push_back({weight, {j, i}, M});
        }

        Kruskal(N);

        adj.clear();
    }
}
