#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;
const int INF = 0x3f3f3f3f;
int nr_vertices, nr_edges;
vector<vector<int>> shortest_path;


void Roy_Floyd()
{
    for (int k = 1; k <= nr_vertices; ++k)
    {
        for (int i = 1; i <= nr_vertices; ++i)
        {
            for (int j = 1; j <= nr_vertices; ++j)
            {
                if (shortest_path[i][k] < INF && shortest_path[k][j] < INF)
                {
                    shortest_path[i][j] = min(shortest_path[i][j], shortest_path[i][k] + shortest_path[k][j]);
                }
            }
        }
    }
}


int main()
{
    ifstream fin("roy-floyd.in");

    fin >> nr_vertices >> nr_edges;
    shortest_path.resize(nr_vertices + 1, vector<int>(nr_vertices + 1, INF));

    while (nr_edges--)
    {
        int i, j, weight;
        fin >> i >> j >> weight;

        shortest_path[i][j] = weight;
    }
    for (int i = 1; i <= nr_vertices; ++i)
    {
        shortest_path[i][i] = 0;
    }

    Roy_Floyd();

    ofstream fout("roy-floyd.out");

    for (int i = 1; i <= nr_vertices; ++i)
    {
        for (int j = 1; j <= nr_vertices; ++j)
        {
            fout << (shortest_path[i][j] == INF ? -1 : shortest_path[i][j]) << " ";
        }
        fout << "\n";
    }
}


// ID: #589.