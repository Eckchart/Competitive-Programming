#include <iostream>
#include <stack>
#include <queue>
#include <vector>
using namespace std;
vector<vector<int>> adjacent_vertices;  // Adjacency list (representation).
int nr_nodes;
int beg_vertex;  // Vertex from which we begin/start the BFS.

// Queue in which we hold vertices not yet visited.
queue<int> Q;
// I reckon you should allocate 'nr_nodes + 1' positions if the nodes are
// numbered from 1 to 'nr_nodes' (i.e. indexed from 1) instead.
vector<bool> is_visited(nr_nodes);
// dist[q] -> number of nodes from chosen source/beginning vertex to
// the vertex number(ed) q.
// parent[q] -> the node (number) from which we came to the node (number) q,
// *IN THE BFS ALGORITHM* (at least that's why I mostly understand it, but it
// makes sense anyhow, I guess).
vector<int> dist(nr_nodes), parent(nr_nodes);


void BFS()
{
    Q.emplace(beg_vertex);
    is_visited[beg_vertex] = true;
    parent[beg_vertex] = -1;

    while (!Q.empty())
    {
        int cur_vertex = Q.front();
        Q.pop();

        for (int adjacent_vertex : adjacent_vertices[cur_vertex])
        // for (int i = 0; i < adjacent_vertices[cur_vertex].size(); ++i)
        {
            // int adjacent_vertex = adjacent_vertices[cur_vertex][i];
            if (!is_visited[adjacent_vertex])
            {
                is_visited[adjacent_vertex] = true;
                dist[adjacent_vertex] = dist[cur_vertex] + 1;
                parent[adjacent_vertex] = cur_vertex;
                Q.emplace(adjacent_vertex);
            }
        }
    }
}


// "If we have to restore *and* display the shortest path from the
// source to some vertex u, it can be done in the following manner:"
// Note: I've renamed the chosen vertex 'u' to just 'vertex', in the function.
void restore_and_display(int chosen_vertex)
{
    // If we haven't visited vertex 'chosen_vertex' beginning from source vertex 'beg_vertex',
    // then that simply means there is *NO* path from source vertex 'beg_vertex' to
    // chosen vertex 'chosen_vertex'.
    if (!is_visited[chosen_vertex])
    {
        cout << "There is *NO* path from (source) vertex " << beg_vertex << " to (chosen) vertex " << chosen_vertex << ".";
    }
    else
    {
        cout << "Path exists!\n";
        stack<int> path;
        for (int cur_vertex = chosen_vertex; cur_vertex != -1; cur_vertex = parent[cur_vertex])
        {
            path.emplace(cur_vertex);
        }

        cout << "Path is: ";
        while (!path.empty())
        {
            cout << path.top() << " ";
            path.pop();
        }
    }
}


int main()
{
    nr_nodes = 5;
    adjacent_vertices.assign(6, vector<int>());
    parent.resize(nr_nodes + 1);
    adjacent_vertices[1].push_back(2);
    adjacent_vertices[2].push_back(3);
    adjacent_vertices[3].push_back(4);
    beg_vertex = 1;
    is_visited.resize(nr_nodes);
    dist.resize(6);
    BFS();
    restore_and_display(4);
}
