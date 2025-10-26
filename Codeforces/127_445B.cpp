#include <iostream>
#include <vector>
#include <bitset>
using namespace std;
using LL = long long;
vector<vector<int>> adj(51);
bitset<51> is_visited;
int nr_connected_components;


void dfs(const int &chemical)
{
    is_visited[chemical] = 1;

    for (const int &adj_chem : adj[chemical])
    {
        if (!is_visited[adj_chem])
        {
            dfs(adj_chem);
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int i, j;
        cin >> i >> j;

        adj[i].emplace_back(j);
        adj[j].emplace_back(i);
    }

    for (int chemical = 1; chemical <= n; ++chemical)
    {
        if (!is_visited[chemical])
        {
            ++nr_connected_components;
            dfs(chemical);
        }
    }

    // If you think about this for a while, you'll realise at least intuitively why
    // this does work.
    cout << (1LL << (n - nr_connected_components));
}