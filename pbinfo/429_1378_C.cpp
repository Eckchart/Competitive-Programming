#include <fstream>
#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <random>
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
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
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
const int MAX_N = 15e1, MAX_TYPE = 1e2;
vector<int> parent, tree_size;


void make_set(const int node)
{
    parent[node] = node;
    tree_size[node] = 1;
}


int find_leader(const int node)
{
    if (node == parent[node])
    {
        return node;
    }
    return parent[node] = find_leader(parent[node]);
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
    ifstream cin("flori2.in");
    ofstream cout("flori2.out");

    int n, k;
    cin >> n >> k;
    parent.resize(n + MAX_TYPE + 1), tree_size.resize(n + MAX_TYPE + 1);
    for (int node = 0; node <= MAX_TYPE + n; ++node)
    {
        make_set(node);
    }

    vector<vector<int>> girls(n, vector<int>(k));
    for (int girl = 0; girl < n; ++girl)
    {
        for (int i = 0; i < k; ++i)
        {
            cin >> girls[girl][i];

            unite_sets(girl + MAX_TYPE + 1, girls[girl][i]);
        }
    }

    bitset<MAX_N> was_output;
    for (int girl_1 = 0; girl_1 < n; ++girl_1)
    {
        if (was_output[girl_1])
        {
            continue;
        }
        
        cout << girl_1 + 1 << " ";
        was_output[girl_1] = true;
        for (int girl_2 = girl_1 + 1; girl_2 < n; ++girl_2)
        {
            if (find_leader(girl_1 + MAX_TYPE + 1) == find_leader(girl_2 + MAX_TYPE + 1) && !was_output[girl_2])
            {
                cout << girl_2 + 1 << " ";
                was_output[girl_2] = true;
            }
        }
        cout << "\n";
    }
}
