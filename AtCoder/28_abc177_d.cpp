#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_NODES = 2e5;
vector<int> parent(MAX_NODES + 1), tree_size(MAX_NODES + 1);


inline void make_set(const int vertex)
{
    parent[vertex] = vertex;
    tree_size[vertex] = 1;
}


int find_leader(const int vertex)
{
    if (vertex == parent[vertex])
    {
        return vertex;
    }
    return parent[vertex] = find_leader(parent[vertex]);
}


void unite_sets(int node1, int node2)
{
    node1 = find_leader(node1);
    node2 = find_leader(node2);

    if (node1 != node2)
    {
        if (tree_size[node1] < tree_size[node2])
        {
            swap(node1, node2);
        }

        parent[node2] = node1;
        tree_size[node1] += tree_size[node2];
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N, M;
    cin >> N >> M;

    for (int node = 1; node <= N; ++node)
    {
        make_set(node);
    }
    
    while (M--)
    {
        int A, B;
        cin >> A >> B;

        unite_sets(A, B);
    }

    cout << *max_element(begin(tree_size), end(tree_size));
}
