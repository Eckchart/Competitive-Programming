// Notes: See https://cp-algorithms.com/graph/depth-first-search.html
// for more things on DFS, other than the one simple and straightforward
// implementation.


// ----------------------------------------------------------
#include <iostream>
#include <vector>
using namespace std;

// ADJACENCY LIST
vector<vector<int>> adjacent_vertices;

// Better than std::bitset<>, since you can allocate number of needed places
// dynamically, instead of having to know them (the number of needed places)
// at compile time (and *yes*, the elements do occupy 1 bit and *not* 1 byte / 8 bits,
// just like std::bitset<>).
// Self-explanatory on what it is for.
vector<bool> is_visited;

int nr_vertices;


void Depth_First_Search(int cur_vertex)
{
    is_visited[cur_vertex] = true;
    for (int adjacent_vertex : adjacent_vertices[cur_vertex])
    {
        if (!is_visited[cur_vertex])
        {
            Depth_First_Search(adjacent_vertex);
        }
    }
}