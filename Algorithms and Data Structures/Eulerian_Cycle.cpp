#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


// Theorems:
// - An *undirected* graph has an Eulerian cycle *IFF* every node has an even degree and all vertices with nonzero degree belong to a single CC.
// - An *undirected* graph has an Eulerian path *IFF* there are *at most* 2 nodes with an odd degree (there *can't* be only 1 node with an odd degree),
//   and all vertices with nonzero degree belong to a single CC.
//   If there are 2 nodes with an odd degree, the Eulerian path begins at a node with an odd degree, and ends at the other node with an odd degree.
//   If there are 0 nodes with an odd degree, any Eulerian path will be an Eulerian cycle.
// - A *directed* graph has an Eulerian cycle *IFF* every vertex has equal in-degree and out-degree, and all of its vertices with nonzero
//   degree belong to a single SCC.
// - A *directed* graph as an Eulerian trail/chain *IFF* there are *exactly* two nodes, such that the out-degree of the first is one more than its
//   in-degree, and the in-degree of the second is one more than its out-degree, and *all* the other nodes have equal in-degree and out-degree,
//   and all of its vertices with nonzero degree belong to a single SCC. In this case, every Eulerian trail begins at the node which has out-degree = 1 + in-degree,
//   and ends at the node which has in-degree = 1 + out-degree. If all nodes have equal in-degree and out-degree, and all vertices with nonzero degree
//   belong to a single SCC, every Eulerian trail will just be an Eulerian cycle.

// - Notes:
// - trail = A walk without repeated edges.
// - walk = A finite or infinite sequence of edges which joins a sequence of vertices. Walks are also sometimes called *chains*.
//          A walk is open if its first and last vertices are distinct, and closed if they are repeated (the same / equal).
// - Eulerian trail = Eulerian path.


// Getting an Eulerian Cycle, HIERHOLZER's Algorithm.

// For *UNDIRECTED* graphs (this also checks if an Eulerian cycle can exist at all, i.e. if all vertices have even degree):
// Note: for *undirected* graphs, it doesn't matter whether you display the resulting Eulerian cycle (in the 'res' vector here)
// in normal or reverse order, but it *does* matter for *directed* graphs, where, if there is an arc between node 'u' and node 'v',
// you can't necessarily both go from 'u' to 'v' *AND* from 'v' to 'u'.

/*
int main()
{
    int N, M;  // N - nr. nodes, M - nr. edges.
    cin >> N >> M;
    
    // A kind of adjacency list, but instead of what it usually represents, edges_of_node[i] now
    // represents the "edges" vertex 'i' belongs to (which, the edges are encoded in a pretty cool way,
    // as seen below, to aid us in quickly deleting an edge and getting the neighbour of a node in O(1);
    // Nodes are indexed from 1, edge indices are indexed from 0.
    vector<vector<int>> edges_of_node(N + 1);
    vector<int> edges(M), deg(N + 1);
    for (int cur_edge_idx = 0; cur_edge_idx < M; ++cur_edge_idx)
    {
        int x, y;
        cin >> x >> y;

        edges[cur_edge_idx] = x ^ y;
        edges_of_node[x].emplace_back(cur_edge_idx);
        edges_of_node[y].emplace_back(cur_edge_idx);
        ++deg[x], ++deg[y];
    }
    
    bool can_have_Eulerian_cycle{true};
    for (int node = 1; node <= N && can_have_Eulerian_cycle; ++node)
    {
        can_have_Eulerian_cycle &= deg[node] % 2 == 0;
    }
    if (!can_have_Eulerian_cycle)
    {
        cout << "-1";
        return 0;
    }

    stack<int> cur_simple_cycle;
    vector<int> res;
    cur_simple_cycle.emplace(1);
    while (!cur_simple_cycle.empty())
    {
        const int cur_node = cur_simple_cycle.top();
        if (edges_of_node[cur_node].empty())
        {
            cur_simple_cycle.pop();
            res.emplace_back(cur_node);
        }
        else
        {
            const int edge_idx = edges_of_node[cur_node].back();
            edges_of_node[cur_node].pop_back();
            if (~edges[edge_idx])
            {
                edges[edge_idx] = -1;
                const int adj_node = edges[edge_idx] ^ cur_node;
                cur_simple_cycle.emplace(adj_node);
            }
        }
    }

    for (const int node : res)
    {
        cout << node << " ";
    }
}
*/

// For *DIRECTED* graphs we won't need to represent the graph in such a "cryptic" way, like we do
// above for *undirected* graphs, since, when removing an edge (say u->v), we *don't* *also* have to
// somehow remove the edge v->u (which is why we do all that cryptic stuff), like we *have* to for
// *undirected* graphs, so we can just represent the graph normally with a normal adjacency list and
// do our thing thereafter :)
// This also checks if an Eulerian circuit exists at all (in-degree = out-degree for every vertex).

/*
int main()
{
    int N, M;
    cin >> N >> M;

    vector<vector<int>> adj(N + 1);
    vector<int> in_degree(N + 1), out_degree(N + 1);
    while (M--)
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        ++out_degree[x], ++in_degree[y];
    }

    bool can_have_Eulerian_circuit{true};
    for (int node = 1; node <= N; ++node)
    {
        can_have_Eulerian_circuit &= out_degree[node] == in_degree[node];
    }
    if (!can_have_Eulerian_circuit)
    {
        cout << "-1";
        return 0;
    }

    stack<int> cur_simple_circuit, res;
    cur_simple_circuit.emplace(1);
    while (!cur_simple_circuit.empty())
    {
        const int cur_node = cur_simple_circuit.top();
        if (adj[cur_node].empty())
        {
            res.emplace(cur_node);
            cur_simple_circuit.pop();
        }
        else
        {
            const int adj_node = adj[cur_node].back();
            adj[cur_node].pop_back();
            cur_simple_circuit.emplace(adj_node);
        }
    }

    cout << "Eulerian circuit: ";
    for ( ; !res.empty(); res.pop())
    {
        cout << res.top() << " ";
    }
}
*/

// Note: I won't provide the code for also printing an Eulerian directed trail / Eulerian trail for directed / undirected graphs,
// but basically what you do, is that, for *directed* graphs: let the vertex having out-degree = in-degree + 1 be named 'x', and
// the vertex having in-degree = out-degree + 1 be named 'y'. Then, add the edge 'y -> x' in this *directed* graph and then find
// its Eulerian circuit using the algorithm above (or whatever algorithm you fancy). Whilst displaying the resulting Eulerian
// circuit, just skip that edge (which I imagine is probably trivial to implement, I think) and there you go; for *undirected* graphs:
// let 'x' be a vertex having odd degree, and let 'y' be *the other* vertex having odd degree. Then, do basically the same as for
// *directed* graphs: add the *undirected* edge 'x -> y' and find the Eulerian cycle of this new graph using whatever algorithm. Then,
// when displaying the resulting Eulerian cycle, just skip the *undirected* edge 'x -> y', which, again, is probably still trivial to
// implement even for *undirected* graphs.
