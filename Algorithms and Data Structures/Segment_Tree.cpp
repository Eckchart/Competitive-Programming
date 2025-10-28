// Simple Segment Tree with sum / 1-element-update queries.

#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
int n, max_idx;
vector<int> arr, segtree;


inline int merge(const int nr1, const int nr2)  // T(n) (= O(1) in *this* case).
{
    return nr1 + nr2;
}


int build(const int vertex_idx, const int node_left, const int node_right)  // O(n * T(n)) (see bottom for what T(n) is).
{
    if (node_left == node_right)
    {
        segtree[vertex_idx] = arr[node_left];  // or 'arr[right]', obvs.
        return segtree[vertex_idx];
    }
    const int m = node_left + (node_right - node_left) / 2;
    segtree[vertex_idx] = merge(build(2 * vertex_idx, node_left, m), build(2 * vertex_idx + 1, m + 1, node_right));
    return segtree[vertex_idx];
}


int sum_query(const int vertex_idx, const int node_left, const int node_right, const int query_left, const int query_right)  // O(log(n) * T(n)) (see bottom for what T(n) is).
{
    if (query_left > query_right)
    {
        return 0;
    }
    if (tie(node_left, node_right) == tie(query_left, query_right))
    {
        return segtree[vertex_idx];
    }
    const int m = node_left + (node_right - node_left) / 2;
    return merge(sum_query(2 * vertex_idx, node_left, m, query_left, min(m, query_right)),
                 sum_query(2 * vertex_idx + 1, m + 1, node_right, max(m + 1, query_left), query_right));
}


int update_query(const int vertex_idx, const int node_left, const int node_right, const int query_pos, const int query_new_val)  // O(log(n) * T(n)) (see bottom for what T(n) is).
{
    if (node_left == node_right)
    {
        assert(tie(node_left, node_right) == tie(query_pos, query_pos));
        segtree[vertex_idx] = query_new_val;
        return segtree[vertex_idx];
    }
    const int m = node_left + (node_right - node_left) / 2;
    if (query_pos <= m)
    {
        // Modify only left subtree.
        segtree[vertex_idx] = merge(update_query(2 * vertex_idx, node_left, m, query_pos, query_new_val), segtree[2 * vertex_idx + 1]);
    }
    else
    {
        // Modify only right subtree.
        segtree[vertex_idx] = merge(segtree[2 * vertex_idx], update_query(2 * vertex_idx + 1, m + 1, node_right, query_pos, query_new_val));
    }   
    return segtree[vertex_idx];
}


// NOTE: T(n) is the (time) complexity of the MERGE function, in this case being O(1) since it's
// just the addition operation.
