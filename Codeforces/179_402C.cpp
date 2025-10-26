#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int nr_vertices, p;
        cin >> nr_vertices >> p;

        int nr_edges = 2 * nr_vertices + p;
        for (int cur_vertex = 1; nr_edges; ++cur_vertex)
        {
            for (int adj_vertex = cur_vertex + 1; nr_edges && adj_vertex <= nr_vertices; ++adj_vertex)
            {
                cout << cur_vertex << " " << adj_vertex << "\n";
                --nr_edges;
            }
        }
    }
}
