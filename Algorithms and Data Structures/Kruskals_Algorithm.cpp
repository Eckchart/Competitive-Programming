#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using pii = pair<int, int>;


// KRUSKAL'S ALGORITHM WITH DISJOINT-SET DATA STRUCTURE WITH UNION BY SIZE;
// TIME COMPLEXITY: O(nr_edges * log(nr_nodes) + nr_nodes + nr_edges) = O(nr_edges * log(nr_nodes)).
// We can also do the disjoint-set operations via union by height/depth, e.g. like in the
// following source: https://cp-algorithms.com/graph/mst_kruskal_with_dsu.html.


vector<int> parent, tree_size;


void make_set(const int &vertex)
{
    parent[vertex] = vertex;
    tree_size[vertex] = 1;
}


int find_leader(const int &vertex)
{
    if (parent[vertex] == vertex)
    {
        return vertex;
    }
    return parent[vertex] = find_leader(parent[vertex]);
}


void unite_sets(int &set1, int &set2)
{
    set1 = find_leader(set1);
    set2 = find_leader(set2);

    if (set1 != set2)
    {
        if (tree_size[set1] < tree_size[set2])
        {
            swap(set1, set2);
        }

        tree_size[set1] += tree_size[set2];
        parent[set2] = set1;
    }
}


// Kruskal per-se begins here.

int nr_nodes;
// Adjacency list.
// Second element of the pair is an edge u-v, while the first element of the pair
// is the cost of going from 'u' to 'v' (or 'v' to 'u').
vector<pair<int, pii>> adj;


void Kruskal()
{
    // Total cost of the MST.
    int total_weight = 0;
    
    parent.resize(nr_nodes + 1);
    tree_size.resize(nr_nodes + 1);

    for (int node = 1; node <= nr_nodes; ++node)
    {
        make_set(node);
    }
    
    sort(begin(adj), end(adj), greater<pair<int, pii>>());

    // We will only make nr_nodes - 1 iterations, in the end gettting an MST with
    // 'nr_nodes - 1' edges.
    for (int i = 1; i < nr_nodes; ++i)
    {
        int CC1, CC2;

        do
        {
            CC1 = adj.back().second.first;
            CC2 = adj.back().second.second;
            adj.pop_back();
        } while ((CC1 = find_leader(CC1)) == (CC2 = find_leader(CC2)));

        // By this point, we will be sure to *NOT* form a cycle by merging the
        // connected components 'CC1' and 'CC2'.
        total_weight += adj.back().first;

        // Also, 'CC1' and 'CC2' will always be their set's leader by this point.
        unite_sets(CC1, CC2);
    }

    cout << "Total cost of MST: " << total_weight;
}


void Kruskal2(const int &nr_nodes)
{
    for (int node = 1; node <= nr_nodes; ++node)
    {
        make_set(node);
    }

    sort(begin(adj), end(adj));

    int total_weight = 0;
    for (const auto &edge : adj)
    {
        int CC1 = find_leader(edge.second.first), CC2 = find_leader(edge.second.second);

        if (CC1 != CC2)
        {
            total_weight += edge.first;
            unite_sets(CC1, CC2);
        }
    }

    cout << "Total cost of MST: " << total_weight;
}


// Obtaining the second-best MST, which uses Kruskal's algorithm as a subproblem.
// Time Complexity: O(nr_edges * log2(nr_nodes) + nr_edges + nr_edges * nr_nodes) = O(nr_edges * nr_nodes).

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
vector<Edge> adj2;


// Now, the algorithm per se:

void Kruskal()
{
    for (int node = 1; node <= nr_nodes; ++node)
    {
        make_set(node);
    }

    sort(begin(adj2), end(adj2));

    int best_total_weight = 0;
    vector<int> res_edges;
    for (const auto &cur_edge : adj2)
    {
        int CC1 = cur_edge.edge.first, CC2 = cur_edge.edge.second;

        if (find_leader(CC1) != find_leader(CC2))
        {
            res_edges.emplace_back(cur_edge.key);
            best_total_weight += cur_edge.weight;
            unite_sets(CC1, CC2);
        }
    }

    cout << "Total cost of MST: " << best_total_weight << " ";

    // BEST MST FOUND;
    // GETTING SECOND BEST MST NOW:

    // Yes, this has to be initialised with an 'INF'-like value, and not
    // 'best_total_weight', since the total cost of the second best MST will always
    // be >= than the total cost of the best MST, so you get erroneous results whenever
    // the total cost of the second best MST is > than the total cost of the best MST
    // (more specifically, you'll always get the total cost of the second best MST to be
    // ERRONEOUSLY equal to the total cost of the best MST).
    int res_sec_best_total_weight = 0X3F3F3F3F;

    for (const auto excluded_edge : res_edges)
    {
        for (int node = 1; node <= nr_nodes; ++node)
        {
            make_set(node);
        }

        int cur_sec_best_total_weight = 0, cur_nr_edges = 0;
        for (const auto &cur_edge : adj2)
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
        // Makes sense, anyway.
        if (cur_nr_edges == nr_nodes - 1)
        {
            res_sec_best_total_weight = min(res_sec_best_total_weight, cur_sec_best_total_weight);
        }
    }

    cout << "Total cost of second-best M.S.T.: " << res_sec_best_total_weight << "\n";
}
