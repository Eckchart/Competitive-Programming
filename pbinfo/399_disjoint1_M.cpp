#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
vector<short> parent, tree_size;
short nr_vertices;
int nr_edges;
short max_nr_nodes = 1;


inline void make_set(const short &vertex)
{
    parent[vertex] = vertex;
    tree_size[vertex] = 1;
}


short find_root(const short &vertex)
{
    if (parent[vertex] == vertex)
    {
        return vertex;
    }
    // If it were 'vertex = find_root(parent[vertex])', then I guess that would be
    // more like path splitting? Otherwise it's path halving.
    // I'm pretty sure it's still fine either way, in fact it's probably more logical
    // to do the latter (i.e. path halving), since the 'vertex' itself (from where we
    // start) will get connected to the root in (the) other functions.
    // IMPORTANT: it seems that doing the path splitting is way slower, especially for
    // larger input, because, I reckon, there are simply more recursive calls which add
    // to the overhead; in fact, in this problem, using path splitting instead of path
    // halving raised the time for the last test by 0.25 seconds!
    return parent[vertex] = find_root(parent[vertex]);
}


void unite_sets(short &node1, short &node2)
{
    node1 = find_root(node1);
    node2 = find_root(node2);

    if (node1 != node2)
    {
        if (tree_size[node1] < tree_size[node2])
        {
            swap(node1, node2);
        }

        parent[node2] = node1;
        tree_size[node1] += tree_size[node2];
        max_nr_nodes = max(max_nr_nodes, tree_size[node1]);
    }
}


// Two numbers are in the same set if they have the same representative/leader,
// or, in this case, two nodes are in the same connected component if they have
// the same (leader, i.e. top-most / bottom-most, depending on the problem) root.
bool is_in_same_connected_component(short &node1, short &node2)
{
    return find_root(node1) == find_root(node2);
}


int main()
{
    cin.sync_with_stdio(0);

    cin >> nr_vertices >> nr_edges;
    parent.resize(nr_vertices + 1);
    tree_size.resize(nr_vertices + 1);

    // Transform all nodes into trees / disjoint sets, where
    // the (only) elements are themselves.
    // Kind of like initialising everything, and making sure it
    // complies with specific initial conditions ;)
    for (short node = 1; node <= nr_vertices; ++node)
    {
        make_set(node);
    }

    while (nr_edges--)
    {
        short command, i, j;
        cin >> command;

        switch (command)
        {
        case 1:
            cin >> i >> j;
            unite_sets(i, j);
            
            break;

        case 2:
            cin >> i >> j;
            cout << (is_in_same_connected_component(i, j) ? "DA\n" : "NU\n");
            
            break;

        default:
            cout << max_nr_nodes << "\n";
        }
    }
}


// ID: #3339.