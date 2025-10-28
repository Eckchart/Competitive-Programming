#include <iostream>
#include <vector>
#include <stack>
using namespace std;
const int INF = 0x3f3f3f3f;  // weight INF means there is no edge


// DENSE GRAPHS; O(nr_nodes^2).

int nr_nodes;
vector<vector<int>> adj(nr_nodes + 1, vector<int>(nr_nodes + 1));  // adjacency **MATRIX**


void Prim(const int &beg_node)
{
    auto get_key = [&](const vector<int> &key, const vector<bool> &is_in_MST) -> int
    {
        int min_cost = INF, res_min_vertex = beg_node;
        for (int node = 1; node <= nr_nodes; ++node)
        {
            if (!is_in_MST[node] && key[node] < min_cost)
            {
                min_cost = key[node];
                res_min_vertex = node;
            }
        }
        return res_min_vertex;
    };

    auto print_MST = [&](const vector<int> &parent, const int total_weight) -> void
    {
        cout << "Total weight of the MST: " << total_weight << "\n";
        
        cout << "Edge, Weight:\n";
        for (int node = 1; node <= nr_nodes; ++node)
        {
            if (node != beg_node)
            {
                cout << node << "-" << parent[node] << " " << adj[node][parent[node]] << "\n";
            }
        }
    };
    
    
    // 'is_in_MST' - true if a node was added to the MST, else false.
    // Initialised to 'false' by default, I reckon...
    vector<bool> is_in_MST(nr_nodes + 1);

    // parent[x] -> parent of node x in the (current) MST; the parent of the
    // beginning node will be a sentinel value, like -1, so we know when to stop;
    // used to display the resulting MST.
    // key[x] -> the *CURRENT* *MINIMUM* cost required to get to node x from some node
    // adjacent to node x.
    vector<int> parent(nr_nodes + 1), key(nr_nodes + 1, INF);
    
    // Total cost of traversing the whole MST.
    int total_weight = 0;

    key[beg_node] = 0;

    // At every iteration we will add a new node to the current MST.
    // Since the MST will contain 'nr_nodes' in the end, we shall simply iterate
    // 'nr_nodes - 1' times, since we have already chosen 1 node ('beg_node').
    for (int i = 1; i < nr_nodes; ++i)
    {
        // Pick vertex with minimum key which is *NOT* in the current MST.
        int min_node = get_key(key, is_in_MST);

        if (min_node == beg_node)
        {
            cout << "An MST of the given graph does *NOT* exist.";
            exit(0);
        }

        // Add the (minimum) cost of the current node to the total cost/weight of
        // the MST.
        total_weight += key[min_node];

        // Add picked minimum vertex to the MST.
        is_in_MST[min_node] = true;

        // Update the minimum vertex's adjacent nodes which aren't already in the current MST.
        // We also update the MST path here.
        for (int adj_node = 1; adj_node <= nr_nodes; ++adj_node)
        {
            // If 'adj[min_node][node]' is 0, then vertices 'min_node' and
            // 'adj_node' are *NOT* adjacent (i.e. they don't have an edge directly
            // connecting them).
            if (adj[min_node][adj_node] == 0)
            {
                continue;
            }

            // 'adj[min_node][adj_node]' represents the cost of going from node 'min_node'
            // to node 'adj_node'.
            if (!is_in_MST[adj_node] && adj[min_node][adj_node] < key[adj_node])
            {
                parent[adj_node] = min_node;
                key[adj_node] = adj[min_node][adj_node];
            }
        }
    }

    print_MST(parent, total_weight);
}


// SPARSE GRAPHS; O(nr_edges * log2(nr_nodes)).

#include <set>
using pii = pair<int, int>;
int nr_nodes;


void Prim(const int &beg_node)
{
    auto print_MST = [&](const vector<int> &parent) -> void
    {
        cout << "Edges of MST:\n";
        for (int node = 1; node <= nr_nodes; ++node)
        {
            if (node != beg_node)
            {
                cout << node << "-" << parent[node] << "\n";
            }
        }
    };

    // Adjacency list with {weight, node} pair.
    vector<vector<pii>> adj(nr_nodes + 1);

    // Total cost of traversing the whole MST.
    int total_weight = 0;

    vector<int> parent(nr_nodes + 1), key(nr_nodes + 1);
    vector<bool> is_in_MST(nr_nodes + 1);

    // Q.second = the node;
    // Q.first = the *CURRENT* key of that node.
    set<pii> Q;
    Q.insert({0, beg_node});
    key[beg_node] = 0;
    for (int node = 1; node <= nr_nodes; ++node)
    {
        if (Q.empty())
        {
            cout << "An MST of the given graph does *NOT* exist.";
            exit(0);
        }

        total_weight += begin(Q)->first;
        int min_node = begin(Q)->second;
        is_in_MST[min_node] = true;
        // Remove min node from queue, since we solved for it (from here on, it only
        // remains to update its adjacent nodes which aren't in the current MST).
        Q.erase(begin(Q));

        for (const pii &adj_node : adj[min_node])
        {
            if (!is_in_MST[adj_node.second] && adj_node.first < key[adj_node.second])
            {
                // I reckon nothing happens if the pair '{key[adj_node.second], adj_node.second}' isn't in the queue.
                Q.erase({key[adj_node.second], adj_node.second});
                key[adj_node.second] = adj_node.first;
                parent[adj_node.second] = min_node;
                Q.emplace(adj_node);
            }
        }
    }

    print_MST(parent);
}
