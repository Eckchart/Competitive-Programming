#include <deque>
#include <fstream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
int N, M, G;
deque<int> nodes;
vector<vector<pii>> adj;
vector<int> min_less_res;


inline bool is_dang(const int &resistance)
{
    return resistance < G;
}


void bfs(const int &beg)
{
    nodes.emplace_front(beg);
    min_less_res[beg] = 0;

    while (!nodes.empty())
    {
        const int node = nodes.front();
        nodes.pop_front();

        for (const pii &adj_node : adj[node])
        {
            if (min_less_res[adj_node.first] == -1)
            {
                if (is_dang(adj_node.second))
                {
                    min_less_res[adj_node.first] = min_less_res[node] + 1;
                    nodes.emplace_back(adj_node.first);
                }
                else
                {
                    min_less_res[adj_node.first] = min_less_res[node];
                    nodes.emplace_front(adj_node.first);
                }
            }
            else
            {
                if (is_dang(adj_node.second) && min_less_res[node] + 1 < min_less_res[adj_node.first])
                {
                    min_less_res[adj_node.first] = min_less_res[node] + 1;
                    nodes.emplace_back(adj_node.first);
                }
                else if (!is_dang(adj_node.second) && min_less_res[node] < min_less_res[adj_node.first])
                {
                    min_less_res[adj_node.first] = min_less_res[node];
                    nodes.emplace_front(adj_node.first);
                }
            }
        }
    }
}


int main()
{
    ifstream cin("camionas.in");
    ofstream cout("camionas.out");

    cin >> N >> M >> G;
    adj.resize(N + 1);
    min_less_res.resize(N + 1, -1);

    while (M--)
    {
        int x, y, g;
        cin >> x >> y >> g;

        adj[x].push_back({y, g});
        adj[y].push_back({x, g});
    }

    bfs(1);

    cout << min_less_res[N];
}
