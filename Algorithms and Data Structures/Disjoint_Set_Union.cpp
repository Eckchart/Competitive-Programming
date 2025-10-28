#include <iostream>
#include <vector>
using namespace std;
int nr_vertices;
// The *immediate* parent of a vertex
// (roughly speaking, the node right above the vertex).
vector<int> parent(nr_vertices + 1);  


// ========= UNOPTIMISED INITIAL IMPLEMENTATIONS (from cp-algorithms.com) ==========


inline void make_set1(const int &vertex)
{
    // Parent of this vertex is itself (i.e. this vertex is the root
    // of the tree which may contain other nodes later).
    parent[vertex] = vertex;
}


// Originally named 'find_set', but I reckon for the graph-theoretic interpretation,
// it makes more sense to name it 'find_root'.
// Without any optimisation (such as path compression), the trees will degenerate
// into long chains, making each call of this O(n) ('n' is the number of nodes/edges between
// 'vertex' and the root of the tree, I reckon).
int find_root1(const int &vertex)
{
    if (vertex == parent[vertex])
    {
        return vertex;
    }
    return find_root1(parent[vertex]);
}


void unite_sets1(int node1, int node2)
{
    node1 = find_root1(node1);
    node2 = find_root1(node2);

    if (node1 != node2)
    {
        parent[node2] = node1;  // Or 'parent[a] = b', doesn't matter *HERE*.
    }
}


// ======================= PATH OPTIMISATION ============================


// PATH COMPRESSION (there is also path halving and splitting):

// Note: This is still O(log n) (i.e. not optimal) if one doesn't use union by size/rank.
int find_root2(const int &vertex)
{
    if (vertex == parent[vertex])
    {
        return vertex;
    }
    return parent[vertex] = find_root2(parent[vertex]);
}


// ========================= UNION OPITMISATION ======================================


// UNION BY SIZE (i.e. number of nodes in the tree):

// The rank of a tree (taken here to mean the number of
// nodes in the tree, since this is the union by *size*)
// having root vertex some vertex x.
vector<int> tree_rank(nr_vertices + 1);


inline void make_set2(const int &vertex)
{
    parent[vertex] = vertex;
    tree_rank[vertex] = 1;
}


void unite_sets2(int node1, int node2)
{
    node1 = find_root2(node1);
    node2 = find_root2(node2);
    
    if (node1 != node2)
    {
        // The one with the lower size gets attached
        // to the one with the bigger size.
        if (tree_rank[node1] < tree_rank[node2])
        {
            swap(node1, node2);
        }

        parent[node2] = node1;
        tree_rank[node1] += tree_rank[node2];
    }
}


// UNION BY RANK/HEIGHT (i.e. the maximum / upper bound on the tree
// depth, which gets smaller when applying path compression) (i.e.,
// the 'tree_rank' vector will represent the tree's upper bound on
// its height / depth, you get it).


inline void make_set3(const int &vertex)
{
    parent[vertex] = vertex;
    tree_rank[vertex] = 0;
}


void unite_sets3(int node1, int node2)
{
    node1 = find_root2(node1);
    node2 = find_root2(node2);

    if (node1 != node2)
    {
        if (tree_rank[node1] < tree_rank[node2])
        {
            swap(node1, node2);
        }

        parent[node2] = node1;
        if (tree_rank[node1] == tree_rank[node2])
        {
            ++tree_rank[node1];
        }
    }
}
