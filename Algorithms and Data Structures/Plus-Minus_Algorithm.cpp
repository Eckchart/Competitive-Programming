#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


// ======================= TIME COMPLEXITY: O(n^2), n = nr. vertices =======================


/* 'NON_TRANS' -> non-tranposed, 'TRANS' -> transposed. */
enum { NON_TRANS, TRANS };


/**
 * @param NR_NODES: the number of nodes given in the current testcase.
 */
void Plus_Minus(const int NR_NODES)
{
    vector<vector<bool>> is_adj(NR_NODES + 1, vector<bool>(NR_NODES + 1));  // adjacency matrix
    // idx_SCC[i] - index (beginning from 0) of the strongly connected component that vertex 'i' belongs to.
    vector<int> idx_SCC(NR_NODES + 1, -1);
    vector<bool> was_visited[2];  // For when doing DFS to mark the nodes with plus/minus.
    was_visited[NON_TRANS].resize(NR_NODES + 1), was_visited[TRANS].resize(NR_NODES + 1);

    int idx_last_SCC = 0;  // Will represent, in the end, the index (beginning from 0) of the last SCC found.

    // If 'tranposed' = 0, we're marking the nodes with 'plus', otherwise we're marking them with 'minus'.
    // (well, it works vice-versa as well, so whatever).
    auto dfs = [&](auto &Self, int vertex, const bool transposed) -> void
    {
        was_visited[transposed][vertex] = 1;
        for (int cand_adj_node = 1; cand_adj_node <= NR_NODES; ++cand_adj_node)
        {
            if (was_visited[transposed][cand_adj_node])
            {
                continue;
            }
            
            if (transposed && is_adj[cand_adj_node][vertex])
            {
                Self(Self, cand_adj_node, transposed);
            }
            else if (!transposed && is_adj[vertex][cand_adj_node])
            {
                Self(Self, cand_adj_node, transposed);
            }
        }
    };

    // The algorithm per se, basically.
    for (int node = 1; node <= NR_NODES; ++node)
    {
        if (idx_SCC[node] == -1)  // if no SCC was found for the current node so far
        {
            dfs(dfs, node, NON_TRANS), dfs(dfs, node, TRANS);

            for (int cand_SCC_node = 1; cand_SCC_node <= NR_NODES; ++cand_SCC_node)
            {
                if (was_visited[NON_TRANS][cand_SCC_node] && was_visited[TRANS][cand_SCC_node])
                {
                    idx_SCC[cand_SCC_node] = idx_last_SCC;
                }
            }

            // A single node is considered an SCC as well, so we always increment this
            // whenever we find a node which currently doesn't belong to any SCC.
            ++idx_last_SCC;

            // Reset arrays for possible next DFS-es.
            for (const auto state : {NON_TRANS, TRANS})
            {
                was_visited[state].assign(NR_NODES + 1, 0);
            }
        }
    }
}
