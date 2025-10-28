#include <iostream>
#include <bitset>
#include <vector>
#include <algorithm>
#define INF 1e5  // Will be equal to a sufficiently large number in problems.
using namespace std;
int nr_vertices{200};

// shortest_path[i][i] = 0, for any vertex 'i'; otherwise, for vertices 'i' and 'j' *distinct*:
// shortest_path[i][j] = w, if there exists an edge between vertex 'i' and 'j' of weight 'w', otherwise:
// shortest_path[i][j] = INF, if there doesn't exist an edge between vertex 'i' and 'j'.
// Also, from https://cp-algorithms.com/graph/all-pair-shortest-path-floyd-warshall.html :
// Let us run the usual Floyd-Warshall algorithm for a given graph. Then a shortest path
// between vertices 'i' and 'j' does not exist, if and only if, there is a vertex 't' that
// is reachable from 'i' and also from 'j', for which shortest_path[j][j] < 0 (because we have
// a negative cycle in our graph, I think).
vector<vector<int>> shortest_path(nr_vertices, vector<int>(nr_vertices, INF));

// If 'path[i][j] = k', that means that in the shortest path between vertices 'i', 'j',
// we encounter the vertex 'k' as an "intermediate" vertex.
// If 'path[i][j] = -1', that means there is *no* intermediate vertex in the shortest
// path of the vertices 'i', 'j', which, I guess, happens when there is *no* path from
// 'i' to 'j', there exists an edge from 'i' to 'j' or 'i' and 'j' coincide ('i' = 'j'),
// and stuff like that. This case is actually the base case in the function where we
// (recursively) print the path between two vertices.
vector<vector<int>> path(nr_vertices, vector<int>(nr_vertices, -1));


// ========= TIME COMPLEXITY: O(V ^ 3), V = NR. VERTICES ============
// ============== ADDITIONAL SPACE COMPLEXITY: O(1) =================


// Note: this version also works for negative weights.
// See https://cp-algorithms.com/graph/all-pair-shortest-path-floyd-warshall.html
// for real (number) weights + additional information (such as how to restore
// the paths etc.).
void Roy_Floyd()
{
    for (int k = 0; k < nr_vertices; ++k)
    {
        shortest_path[k][k] = 0;
        for (int i = 0; i < nr_vertices; ++i)
        {
            for (int j = 0; j < nr_vertices; ++j)
            {
                if (shortest_path[i][k] < INF && shortest_path[k][j] < INF
                    && shortest_path[i][k] + shortest_path[k][j] < shortest_path[i][j])
                {
                    shortest_path[i][j] = shortest_path[i][k] + shortest_path[k][j];
                    path[i][j] = k;
                }
            }
        }
    }
}


// Build/Print the shortest path between vertices 'i' and 'j'.
// This function doesn't check that a path between the two vertices even
// exists, but I reckon that's pretty easy to check ourselves before calling
// the function.
void print_path(const int i, const int j)
{
    if (path[i][j] == -1)
    {
        // If you do 'cout << i', then the initial end node won't be printed (and so
        // we'd have to do that manually), and if you do 'cout << j', then the initial
        // start node won't be printed (and so we'd have to do that manually); not sure
        // if there is a fix to this..
        cout << i << " ";

        return;
    }
    print_path(i, path[i][j]);
    print_path(path[i][j], j);
}


// =============================== Related Problems ===================================


// Transitive closure of a graph, based on Roy-Floyd / Matrix multiplication idea.
// Time Complexity: O(nr_nodes^3). A time complexity of O(nr_nodes^2) is also possible,
// by using DFS.
const int nr_nodes{10};
// 'is_reachable' is assumed to be the adjacency matrix of the input graph.
bitset<nr_nodes + 1> is_reachable[nr_nodes + 1];


void transitive_closure()
{
    for (int k = 1; k <= nr_nodes; ++k)
    {
        // A vertex is reachable from itself to itself, but we have to set this manually,
        // as it may not be set when building the adjacency matrix from the given input.
        is_reachable[k][k] = 1;
        for (int i = 1; i <= nr_nodes; ++i)
        {
            for (int j = 1; j <= nr_nodes; ++j)
            {
                is_reachable[i][j] = is_reachable[i][j] | (is_reachable[i][k] & is_reachable[k][j]);
            }
        }
    }

    // 'is_reachable[][]' now represents the transitive closure of the input graph.
    for (int i = 1; i <= nr_nodes; ++i)
    {
        for (int j = 1; j <= nr_nodes; ++j)
        {
            cout << is_reachable[i][j] << " ";
        }
        cout << "\n";
    }
}


// Find road from 'i' to 'j', for all vertices (i, j), such that the
// *maximum* cost of an edge belonging to this road is *minimum*.
void minimax()
{
    vector<vector<int>> adj(nr_vertices + 1, vector<int>(nr_vertices + 1, INF));

    for (int k = 1; k <= nr_vertices; ++k)
    {
        for (int i = 1; i <= nr_vertices; ++i)
        {
            for (int j = 1; j <= nr_vertices; ++j)
            {
                adj[i][j] = min(adj[i][j], max(adj[i][k], adj[k][j]));
            }
        }
    }

    // Now, adj[i][j] = *maximum* cost of an edge belonging to some road beginning 
    // from 'i' and ending at 'j', which is the *minimum* possible such cost.
}


// Find road from 'i' to 'j', for all vertices (i, j), such that the
// *minimum* cost of an edge belonging to this road is *maximum*.
void maximin()
{
    vector<vector<int>> adj(nr_vertices + 1, vector<int>(nr_vertices + 1, -INF));
    
    for (int k = 1; k <= nr_vertices; ++k)
    {
        for (int i = 1; i <= nr_vertices; ++i)
        {
            for (int j = 1; j <= nr_vertices; ++j)
            {
                adj[i][j] = max(adj[i][j], min(adj[i][k], adj[k][j]));
            }
        }
    }

    // Now, adj[i][j] = *minimum* cost of an edge belonging to some road beginning
    // from 'i' and ending at 'j', which is the *maximum* possible such cost.
}


// Find road from 'i' to 'j', for all vertices (i, j), such that the edge with
// the maximum cost belonging to this road is maximum
void longest_path_DAG()
{
    vector<vector<int>> adj(nr_vertices + 1, vector<int>(nr_vertices + 1, -INF));

    for (int k = 1; k <= nr_vertices; ++k)
    {
        for (int i = 1; i <= nr_vertices; ++i)
        {
            for (int j = 1; j <= nr_vertices; ++j)
            {
                if (adj[i][k] > -INF && adj[k][j] > -INF)
                {
                    adj[i][j] = max(adj[i][j], max(adj[i][k], adj[k][j]));
                }
            }
        }
    }

    // Now, adj[i][j] = *maximum* cost of an edge belonging to some road beginning
    // from 'i' and ending at 'j', which is the *maximum* possible such cost.
}


// Counts the number of roads from 'i' to 'j', for all vertices (i, j).
void count_paths()
{
    // 'adj' = adjacency matrix of the input graph, initially.
    vector<vector<int>> adj(nr_vertices + 1, vector<int>(nr_vertices + 1));

    for (int k = 1; k <= nr_vertices; ++k)
    {
        for (int i = 1; i <= nr_vertices; ++i)
        {
            for (int j = 1; j <= nr_vertices; ++j)
            {
                adj[i][j] += adj[i][k] * adj[k][j];
            }
        }
    }

    // Now, adj[i][j] = number of roads from vertex 'i' to vertex 'j'.
}


bool there_exists_negative_cycle()
{
    /* read input graph... */
    Roy_Floyd();

    for (int node = 1; node <= nr_vertices; ++node)
    {
        if (shortest_path[node][node] < 0)
        {
            // If we enter this then there is a path from 'node' to 'node' of weight < 0, which obviously
            // means that, in the given input graph, there is a negative cycle.
            return true;
        }
    }
    return false;
}


bool any_effective_neg_cycle(const int beg, const int end)
{
    /* read input graph... */
    Roy_Floyd();
    
    for (int inter_node = 1; inter_node <= nr_vertices; ++inter_node)
    {
        if (shortest_path[inter_node][inter_node] < 0 && shortest_path[beg][inter_node] < INF && shortest_path[inter_node][end] < INF)
        {
            // There is a negative cycle beginning at node 'beg' and ending at node 'end'.
            return true;
        }
        /* Or:
         * 'if (shortest_path[inter_node][inter_node] < INF && shortest_path[beg][inter_node] < INF && shortest_path[inter_node][end] < INF)'
         * for a positive cycle (pretty sure..).
         */
    }

    return false;
}


// Returns the (length of the) longest path among all the (lengths of the) shortest paths
// between all possible pairs of vertices (i, j), for 1 <= i <= j <= 'nr_vertices'.
int graph_diameter()
{
    Roy_Floyd();

    int res = 0;
    for (int node1 = 1; node1 <= nr_vertices; ++node1)
    {
        for (int node2 = 1; node2 <= nr_vertices; ++node2)
        {
            res = max(res, shortest_path[node1][node2]);
        }
    }

    return res;
}
