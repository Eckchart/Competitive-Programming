#include <iostream>
#include <vector>
#include <queue>
using namespace std;
vector<vector<int>> adj_vertices;
// in_degree[i] -> equal to the interior degree (d-) of node 'i'.
vector<int> in_degree, topological_sorting;
// Contains all the vertices (at first) which have an interior degree of 0,
// in ascending order.
priority_queue<int, vector<int>, greater<int>> in0_vertices;
int nr_nodes, nr_edges;


void Kahn()
{
ENQUEUE:
    for (int node = 1; node <= nr_nodes; ++node)
    {
        if (in_degree[node] == 0)
        {
            in0_vertices.emplace(node);
        }
    }
    // ---------------------------------------------

    // Count of visited vertices.
    // If not equal to 'nr_nodes' at the end, then the graph
    // contains a cycle and is therefore not a D.A.G. and doesn't
    // have a Topological Ordering.
    int nr_vis_nodes = 0;

    while (!in0_vertices.empty())
    {
    DEQUEUE:
        int node = in0_vertices.top();
        in0_vertices.pop();
        topological_sorting.emplace_back(node);

        // -----------------------------------------

        // Iterate through adjacent vertices and decrease
        // *their* interior degree by 1.
        // If an adjacent node's interior degree becomes 0,
        // add that node onto the queue (enqueue that node).
        // Not hard to see that *these* adjacent nodes can't
        // otherwise already have an in-degree of 0, since
        // they are adjacent to (at least) another node (which
        // is currently the node extracted from the front of the queue).
        for (int adj_vertex : adj_vertices[node])
        {
            if (--in_degree[adj_vertex] == 0)
            {
                in0_vertices.emplace(adj_vertex);
            }
        }

        ++nr_vis_nodes;
    }

    for (int node : topological_sorting)
    {
        cout << node << " ";
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    cin >> nr_nodes >> nr_edges;
    adj_vertices.resize(nr_nodes + 1);
    in_degree.resize(nr_nodes + 1);

    while (nr_edges--)
    {
        int x, y;
        cin >> x >> y;

        adj_vertices[x].emplace_back(y);
        ++in_degree[y];
    }

    Kahn();
}


// Total (time) complexity: O(V * log2(V) + E), V = nr_vertices, E = nr_edges.
// The only difference between this and a normal, random, in non-lexicographical
// order topological sorting is that the queue is a min-heap (topmost element is
// the minimum of the queue; if the topmost element were the maximmum, we'd (obviously)
// get an inverse lexicographical order :D)
// Pretty straightforward in my opinion, not too hard to understand algorithm etc. :)
// Also see this algorithm on the 'Algorithms' project!
// ALso see https://www.geeksforgeeks.org/lexicographically-smallest-topological-ordering.


// ID: #2768.
