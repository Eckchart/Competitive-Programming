#include <iostream>
#include <vector>
#include <queue>
using namespace std;
short n, m;
short len_A, len_B;
vector<vector<short>> adj;
vector<short> side;
vector<bool> is_deleted;
queue<short> Q;


void solve()
{
    for (short vertex = 1; vertex <= n; ++vertex)
    {
        if (side[vertex] == -1)
        {
            Q.emplace(vertex);
            side[vertex] = 1;
            ++len_A;
            
            while (!Q.empty())
            {
                short cur_vertex = Q.front();
                Q.pop();
                if (is_deleted[cur_vertex])
                {
                    continue;
                }
                
                for (short adj_vertex : adj[cur_vertex])
                {
                    if (side[adj_vertex] == -1)
                    {
                        side[adj_vertex] = 3 - side[cur_vertex];
                        ++(side[adj_vertex] == 1 ? len_A : len_B);
                        Q.emplace(adj_vertex);
                    }
                    else if (side[adj_vertex] == side[cur_vertex])
                    {
                        is_deleted[adj_vertex] = 1;
                        
                        // It doesn't actually matter which one you delete, because
                        // "The problem statement says that no vertex has more than two connections.
                        // This means that it can't participate in more than one cycle.
                        // In this setting, it doesn't matter which one of a cycle's vertex is removed.".
                        // (Also see the problem's editorial page: https://codeforces.com/blog/entry/5066)
                        --len_A;

                        // Exclude vertex from its current set... forever.
                        // Not hard to see it messes up stuff if we do
                        // 'side[adj_vertex] = -1' instead...
                        side[adj_vertex] = -2;
                    }
                }
            }
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> m;
    adj.resize(n + 1);
    is_deleted.resize(n + 1);
    side.resize(n + 1, -1);
    
    while (m--)
    {
        short x, y;
        cin >> x >> y;
        adj[x].emplace_back(y);
        adj[y].emplace_back(x);
    }

    solve();
    
    cout << n - (len_A + len_B) + ((len_A + len_B) % 2);
}


// A(n) (equivalent) restatement of the problem might be:
// Given a graph, find out the minimum number of vertices that can
// be "deleted" such that the resulting graph is a bipartite graph and
// the two disjointed sets associated with a bipartite graph have an equal
// number of elements.
// (plus all the other properties the disjoint sets have regarding a bipartite graph).