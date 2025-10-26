#include <fstream>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;
vector<vector<int>> adj_vertices;
stack<int> topologically_sorted_elements;
vector<bool> is_visited;


void DFS(int vertex)
{
    is_visited[vertex] = 1;
    for (int adj_vertex : adj_vertices[vertex])
    {
        if (!is_visited[adj_vertex])
        {
            DFS(adj_vertex);
        }
    }
    topologically_sorted_elements.emplace(vertex);
}


void Topological_Sort(const int &N)
{
    for (int vertex = 1; vertex <= N; ++vertex)
    {
        if (!is_visited[vertex])
        {
            DFS(vertex);
        }
    }
}


int main()
{
    ifstream fin("topsort.in");
    int N, M;
    fin >> N >> M;

    adj_vertices.resize(N + 1);
    while (M--)
    {
        int x, y;
        fin >> x >> y;
        adj_vertices[x].emplace_back(y);
    }

    is_visited.resize(N + 1);
    Topological_Sort(N);

    ofstream fout("topsort.out");
    while (!topologically_sorted_elements.empty())
    {
        fout << topologically_sorted_elements.top() << " ";
        topologically_sorted_elements.pop();
    }
}


// WE ASSUME THE GIVEN GRAPH *IS* A D.A.G. (AND THEREFORE THERE DOES
// EXIST A TOPOLOGICAL SORTING). Now, it is quite trivial to check
// if the given graph is directed (it's either stated in the problem,
// or figured out depending on the problem's description and solution),
// however to check that it is acyclic, you can use DFS (you can research
// how to exactly do that), and that's it.


// ID: #1861.